import Foundation
import Security

/// Stores an already encrypted ZBTC keystore blob in the device Keychain.
/// Pass only the encrypted keystore bytes; never pass a plaintext seed.
final class IOSWalletBlobStore {
    private let service = "org.zbtc.wallet"
    private let account = "encrypted-keystore-v1"

    func save(encryptedBlob: Data) throws {
        guard !encryptedBlob.isEmpty, encryptedBlob.count <= 1_048_576 else {
            throw WalletKeychainError.invalidData
        }
        let deleteQuery: [String: Any] = [
            kSecClass as String: kSecClassGenericPassword,
            kSecAttrService as String: service,
            kSecAttrAccount as String: account
        ]
        SecItemDelete(deleteQuery as CFDictionary)

        let addQuery: [String: Any] = [
            kSecClass as String: kSecClassGenericPassword,
            kSecAttrService as String: service,
            kSecAttrAccount as String: account,
            kSecValueData as String: encryptedBlob,
            kSecAttrAccessible as String: kSecAttrAccessibleWhenUnlockedThisDeviceOnly,
            kSecAttrSynchronizable as String: false
        ]
        let status = SecItemAdd(addQuery as CFDictionary, nil)
        guard status == errSecSuccess else {
            throw WalletKeychainError.status(status)
        }
    }

    func load() throws -> Data? {
        let query: [String: Any] = [
            kSecClass as String: kSecClassGenericPassword,
            kSecAttrService as String: service,
            kSecAttrAccount as String: account,
            kSecReturnData as String: true,
            kSecMatchLimit as String: kSecMatchLimitOne
        ]
        var result: CFTypeRef?
        let status = SecItemCopyMatching(query as CFDictionary, &result)
        if status == errSecItemNotFound { return nil }
        guard status == errSecSuccess, let data = result as? Data else {
            throw WalletKeychainError.status(status)
        }
        return data
    }

    func delete() throws {
        let query: [String: Any] = [
            kSecClass as String: kSecClassGenericPassword,
            kSecAttrService as String: service,
            kSecAttrAccount as String: account
        ]
        let status = SecItemDelete(query as CFDictionary)
        guard status == errSecSuccess || status == errSecItemNotFound else {
            throw WalletKeychainError.status(status)
        }
    }
}

enum WalletKeychainError: Error {
    case invalidData
    case status(OSStatus)
}
