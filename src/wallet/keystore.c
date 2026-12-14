#include "zbtc/wallet/keystore.h"

#include <string.h>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#define ZBTC_WALLET_KDF_N UINT64_C(32768)
#define ZBTC_WALLET_KDF_R UINT64_C(8)
#define ZBTC_WALLET_KDF_P UINT64_C(1)
#define ZBTC_WALLET_KDF_MAX_MEMORY UINT64_C(67108864)
#define ZBTC_WALLET_HEADER_SIZE 40U
#define ZBTC_WALLET_CIPHERTEXT_OFFSET 40U
#define ZBTC_WALLET_TAG_OFFSET 72U

static const uint8_t zbtc_wallet_magic[8] = {
    'Z', 'B', 'T', 'C', 'W', 'L', 'T', '1'
};

static bool zbtc_wallet_passphrase_valid(
    const uint8_t *passphrase,
    size_t passphrase_length)
{
    return passphrase != NULL && passphrase_length > 0U &&
           passphrase_length <= ZBTC_WALLET_PASSPHRASE_MAX_SIZE;
}

static bool zbtc_wallet_derive_key(
    const uint8_t *passphrase,
    size_t passphrase_length,
    const uint8_t salt[ZBTC_WALLET_KEYSTORE_SALT_SIZE],
    uint8_t key[32])
{
    return EVP_PBE_scrypt(
        (const char *)passphrase,
        passphrase_length,
        salt,
        ZBTC_WALLET_KEYSTORE_SALT_SIZE,
        ZBTC_WALLET_KDF_N,
        ZBTC_WALLET_KDF_R,
        ZBTC_WALLET_KDF_P,
        ZBTC_WALLET_KDF_MAX_MEMORY,
        key,
        32U) == 1;
}

bool zbtc_wallet_generate_seed(uint8_t seed[ZBTC_WALLET_SEED_SIZE])
{
    uint8_t generated[ZBTC_WALLET_SEED_SIZE] = {0};
    bool success = false;

    if (seed == NULL) {
        return false;
    }

    if (RAND_bytes(generated, (int)sizeof(generated)) == 1) {
        memcpy(seed, generated, sizeof(generated));
        success = true;
    }

    OPENSSL_cleanse(generated, sizeof(generated));
    return success;
}

bool zbtc_wallet_keystore_encrypt(
    const uint8_t seed[ZBTC_WALLET_SEED_SIZE],
    const uint8_t *passphrase,
    size_t passphrase_length,
    uint8_t output[ZBTC_WALLET_KEYSTORE_SIZE])
{
    uint8_t encoded[ZBTC_WALLET_KEYSTORE_SIZE] = {0};
    uint8_t key[32] = {0};
    EVP_CIPHER_CTX *context = NULL;
    int written = 0;
    int final_written = 0;
    bool success = false;

    if (seed == NULL || output == NULL ||
        !zbtc_wallet_passphrase_valid(passphrase, passphrase_length)) {
        return false;
    }

    memcpy(encoded, zbtc_wallet_magic, sizeof(zbtc_wallet_magic));
    encoded[8U] = (uint8_t)ZBTC_WALLET_KEYSTORE_VERSION;
    encoded[9U] = 0U;
    encoded[10U] = 0U;
    encoded[11U] = 0U;

    if (RAND_bytes(encoded + 12U, (int)ZBTC_WALLET_KEYSTORE_SALT_SIZE) != 1 ||
        RAND_bytes(encoded + 28U, (int)ZBTC_WALLET_KEYSTORE_NONCE_SIZE) != 1 ||
        !zbtc_wallet_derive_key(passphrase, passphrase_length, encoded + 12U, key)) {
        goto cleanup;
    }

    context = EVP_CIPHER_CTX_new();
    if (context == NULL ||
        EVP_EncryptInit_ex(context, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1 ||
        EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_IVLEN,
                            (int)ZBTC_WALLET_KEYSTORE_NONCE_SIZE, NULL) != 1 ||
        EVP_EncryptInit_ex(context, NULL, NULL, key, encoded + 28U) != 1 ||
        EVP_EncryptUpdate(context, NULL, &written, encoded,
                          (int)ZBTC_WALLET_HEADER_SIZE) != 1 ||
        EVP_EncryptUpdate(context, encoded + ZBTC_WALLET_CIPHERTEXT_OFFSET,
                          &written, seed, (int)ZBTC_WALLET_SEED_SIZE) != 1 ||
        EVP_EncryptFinal_ex(context,
                            encoded + ZBTC_WALLET_CIPHERTEXT_OFFSET + (size_t)written,
                            &final_written) != 1 ||
        (size_t)(written + final_written) != ZBTC_WALLET_SEED_SIZE ||
        EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_GET_TAG,
                            (int)ZBTC_WALLET_KEYSTORE_TAG_SIZE,
                            encoded + ZBTC_WALLET_TAG_OFFSET) != 1) {
        goto cleanup;
    }

    memcpy(output, encoded, sizeof(encoded));
    success = true;

cleanup:
    EVP_CIPHER_CTX_free(context);
    OPENSSL_cleanse(key, sizeof(key));
    OPENSSL_cleanse(encoded, sizeof(encoded));
    return success;
}

bool zbtc_wallet_keystore_decrypt(
    const uint8_t encoded[ZBTC_WALLET_KEYSTORE_SIZE],
    const uint8_t *passphrase,
    size_t passphrase_length,
    uint8_t seed[ZBTC_WALLET_SEED_SIZE])
{
    uint8_t key[32] = {0};
    uint8_t plaintext[ZBTC_WALLET_SEED_SIZE] = {0};
    EVP_CIPHER_CTX *context = NULL;
    int written = 0;
    int final_written = 0;
    bool success = false;

    if (encoded == NULL || seed == NULL ||
        !zbtc_wallet_passphrase_valid(passphrase, passphrase_length) ||
        memcmp(encoded, zbtc_wallet_magic, sizeof(zbtc_wallet_magic)) != 0 ||
        encoded[8U] != (uint8_t)ZBTC_WALLET_KEYSTORE_VERSION ||
        encoded[9U] != 0U || encoded[10U] != 0U || encoded[11U] != 0U) {
        return false;
    }

    if (!zbtc_wallet_derive_key(passphrase, passphrase_length, encoded + 12U, key)) {
        goto cleanup;
    }

    context = EVP_CIPHER_CTX_new();
    if (context == NULL ||
        EVP_DecryptInit_ex(context, EVP_aes_256_gcm(), NULL, NULL, NULL) != 1 ||
        EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_IVLEN,
                            (int)ZBTC_WALLET_KEYSTORE_NONCE_SIZE, NULL) != 1 ||
        EVP_DecryptInit_ex(context, NULL, NULL, key, encoded + 28U) != 1 ||
        EVP_DecryptUpdate(context, NULL, &written, encoded,
                          (int)ZBTC_WALLET_HEADER_SIZE) != 1 ||
        EVP_DecryptUpdate(context, plaintext, &written,
                          encoded + ZBTC_WALLET_CIPHERTEXT_OFFSET,
                          (int)ZBTC_WALLET_SEED_SIZE) != 1 ||
        EVP_CIPHER_CTX_ctrl(context, EVP_CTRL_GCM_SET_TAG,
                            (int)ZBTC_WALLET_KEYSTORE_TAG_SIZE,
                            (void *)(encoded + ZBTC_WALLET_TAG_OFFSET)) != 1 ||
        EVP_DecryptFinal_ex(context, plaintext + (size_t)written,
                            &final_written) != 1 ||
        (size_t)(written + final_written) != ZBTC_WALLET_SEED_SIZE) {
        goto cleanup;
    }

    memcpy(seed, plaintext, sizeof(plaintext));
    success = true;

cleanup:
    EVP_CIPHER_CTX_free(context);
    OPENSSL_cleanse(key, sizeof(key));
    OPENSSL_cleanse(plaintext, sizeof(plaintext));
    return success;
}
