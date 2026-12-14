package org.zbtc.wallet.security

import android.content.Context
import android.security.keystore.KeyGenParameterSpec
import android.security.keystore.KeyProperties
import java.io.File
import java.security.KeyStore
import javax.crypto.Cipher
import javax.crypto.KeyGenerator
import javax.crypto.SecretKey
import javax.crypto.spec.GCMParameterSpec

/**
 * Device-bound storage for an already encrypted ZBTC wallet keystore blob.
 * The Android Keystore wrapping key is non-exportable; plaintext seed material
 * must never be passed to this class.
 */
class AndroidWalletBlobStore(context: Context) {
    private val appContext = context.applicationContext
    private val file = File(appContext.noBackupFilesDir, "zbtc-wallet-v1.blob")
    private val alias = "org.zbtc.wallet.blob-key.v1"

    @Synchronized
    fun save(encryptedBlob: ByteArray) {
        require(encryptedBlob.isNotEmpty() && encryptedBlob.size <= MAX_BLOB_SIZE)
        val cipher = Cipher.getInstance(TRANSFORMATION)
        cipher.init(Cipher.ENCRYPT_MODE, getOrCreateKey())
        val ciphertext = cipher.doFinal(encryptedBlob)
        val iv = cipher.iv
        require(iv.size == GCM_IV_SIZE)
        val output = ByteArray(1 + iv.size + ciphertext.size)
        output[0] = FORMAT_VERSION
        System.arraycopy(iv, 0, output, 1, iv.size)
        System.arraycopy(ciphertext, 0, output, 1 + iv.size, ciphertext.size)

        val temporary = File(file.parentFile, file.name + ".tmp")
        temporary.outputStream().use { stream ->
            stream.write(output)
            stream.fd.sync()
        }
        if (!temporary.renameTo(file)) {
            temporary.delete()
            throw IllegalStateException("Unable to commit encrypted wallet storage")
        }
        output.fill(0)
        ciphertext.fill(0)
    }

    @Synchronized
    fun load(): ByteArray? {
        if (!file.exists()) return null
        val encoded = file.readBytes()
        try {
            require(encoded.size in (1 + GCM_IV_SIZE + GCM_TAG_SIZE)..(MAX_BLOB_SIZE + 1 + GCM_IV_SIZE + GCM_TAG_SIZE))
            require(encoded[0] == FORMAT_VERSION)
            val iv = encoded.copyOfRange(1, 1 + GCM_IV_SIZE)
            val ciphertext = encoded.copyOfRange(1 + GCM_IV_SIZE, encoded.size)
            val cipher = Cipher.getInstance(TRANSFORMATION)
            cipher.init(Cipher.DECRYPT_MODE, getOrCreateKey(), GCMParameterSpec(128, iv))
            return cipher.doFinal(ciphertext)
        } finally {
            encoded.fill(0)
        }
    }

    @Synchronized
    fun delete() {
        if (file.exists() && !file.delete()) {
            throw IllegalStateException("Unable to delete encrypted wallet storage")
        }
        val keyStore = KeyStore.getInstance("AndroidKeyStore").apply { load(null) }
        if (keyStore.containsAlias(alias)) keyStore.deleteEntry(alias)
    }

    private fun getOrCreateKey(): SecretKey {
        val keyStore = KeyStore.getInstance("AndroidKeyStore").apply { load(null) }
        (keyStore.getKey(alias, null) as? SecretKey)?.let { return it }
        val generator = KeyGenerator.getInstance(KeyProperties.KEY_ALGORITHM_AES, "AndroidKeyStore")
        generator.init(
            KeyGenParameterSpec.Builder(
                alias,
                KeyProperties.PURPOSE_ENCRYPT or KeyProperties.PURPOSE_DECRYPT
            )
                .setKeySize(256)
                .setBlockModes(KeyProperties.BLOCK_MODE_GCM)
                .setEncryptionPaddings(KeyProperties.ENCRYPTION_PADDING_NONE)
                .setRandomizedEncryptionRequired(true)
                .setUserAuthenticationRequired(false)
                .build()
        )
        return generator.generateKey()
    }

    private companion object {
        const val TRANSFORMATION = "AES/GCM/NoPadding"
        const val FORMAT_VERSION: Byte = 1
        const val GCM_IV_SIZE = 12
        const val GCM_TAG_SIZE = 16
        const val MAX_BLOB_SIZE = 1024 * 1024
    }
}
