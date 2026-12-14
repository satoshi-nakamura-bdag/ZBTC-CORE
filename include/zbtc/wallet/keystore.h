#ifndef ZBTC_WALLET_KEYSTORE_H
#define ZBTC_WALLET_KEYSTORE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_WALLET_SEED_SIZE 32U
#define ZBTC_WALLET_KEYSTORE_VERSION 1U
#define ZBTC_WALLET_KEYSTORE_SALT_SIZE 16U
#define ZBTC_WALLET_KEYSTORE_NONCE_SIZE 12U
#define ZBTC_WALLET_KEYSTORE_TAG_SIZE 16U
#define ZBTC_WALLET_KEYSTORE_SIZE 88U
#define ZBTC_WALLET_PASSPHRASE_MAX_SIZE 1024U

/*
 * Fills output with 32 bytes from OpenSSL's cryptographically secure RNG.
 * Output remains unchanged if generation fails.
 */
bool zbtc_wallet_seed_generate(uint8_t output[ZBTC_WALLET_SEED_SIZE]);

/*
 * Encrypts a 32-byte wallet seed using scrypt and AES-256-GCM.
 * The version-1 KDF parameters are N=32768, r=8, p=1.
 * Passphrases are byte strings; callers must apply their own UI policy.
 */
bool zbtc_wallet_keystore_encrypt(
    const uint8_t seed[ZBTC_WALLET_SEED_SIZE],
    const uint8_t *passphrase,
    size_t passphrase_length,
    uint8_t output[ZBTC_WALLET_KEYSTORE_SIZE]);

/*
 * Decrypts a version-1 keystore. The seed output is unchanged on failure.
 * This function does not provide OS-backed secure storage or memory locking.
 */
bool zbtc_wallet_keystore_decrypt(
    const uint8_t encoded[ZBTC_WALLET_KEYSTORE_SIZE],
    const uint8_t *passphrase,
    size_t passphrase_length,
    uint8_t seed[ZBTC_WALLET_SEED_SIZE]);

#endif
