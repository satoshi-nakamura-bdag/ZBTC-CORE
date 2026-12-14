#include "zbtc/wallet/signing.h"

#include <string.h>

#include <openssl/evp.h>

bool zbtc_wallet_ed25519_public_key(
    const uint8_t private_seed[ZBTC_WALLET_ED25519_SEED_SIZE],
    uint8_t public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE])
{
    uint8_t result[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE];
    size_t result_length = sizeof(result);
    EVP_PKEY *key = NULL;
    bool success = false;

    if (private_seed == NULL || public_key == NULL) {
        return false;
    }

    key = EVP_PKEY_new_raw_private_key(
        EVP_PKEY_ED25519, NULL, private_seed, ZBTC_WALLET_ED25519_SEED_SIZE);
    if (key != NULL &&
        EVP_PKEY_get_raw_public_key(key, result, &result_length) == 1 &&
        result_length == sizeof(result)) {
        memcpy(public_key, result, sizeof(result));
        success = true;
    }

    EVP_PKEY_free(key);
    OPENSSL_cleanse(result, sizeof(result));
    return success;
}

bool zbtc_wallet_ed25519_sign(
    const uint8_t private_seed[ZBTC_WALLET_ED25519_SEED_SIZE],
    const uint8_t *message,
    size_t message_length,
    uint8_t signature[ZBTC_WALLET_ED25519_SIGNATURE_SIZE])
{
    uint8_t result[ZBTC_WALLET_ED25519_SIGNATURE_SIZE];
    size_t result_length = sizeof(result);
    EVP_PKEY *key = NULL;
    EVP_MD_CTX *context = NULL;
    bool success = false;

    if (private_seed == NULL || signature == NULL ||
        (message == NULL && message_length != 0U)) {
        return false;
    }

    key = EVP_PKEY_new_raw_private_key(
        EVP_PKEY_ED25519, NULL, private_seed, ZBTC_WALLET_ED25519_SEED_SIZE);
    context = EVP_MD_CTX_new();
    if (key != NULL && context != NULL &&
        EVP_DigestSignInit(context, NULL, NULL, NULL, key) == 1 &&
        EVP_DigestSign(context, result, &result_length,
                       message, message_length) == 1 &&
        result_length == sizeof(result)) {
        memcpy(signature, result, sizeof(result));
        success = true;
    }

    EVP_MD_CTX_free(context);
    EVP_PKEY_free(key);
    OPENSSL_cleanse(result, sizeof(result));
    return success;
}

bool zbtc_wallet_ed25519_verify(
    const uint8_t public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE],
    const uint8_t *message,
    size_t message_length,
    const uint8_t signature[ZBTC_WALLET_ED25519_SIGNATURE_SIZE])
{
    EVP_PKEY *key = NULL;
    EVP_MD_CTX *context = NULL;
    bool success = false;

    if (public_key == NULL || signature == NULL ||
        (message == NULL && message_length != 0U)) {
        return false;
    }

    key = EVP_PKEY_new_raw_public_key(
        EVP_PKEY_ED25519, NULL, public_key, ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE);
    context = EVP_MD_CTX_new();
    if (key != NULL && context != NULL &&
        EVP_DigestVerifyInit(context, NULL, NULL, NULL, key) == 1 &&
        EVP_DigestVerify(context, signature, ZBTC_WALLET_ED25519_SIGNATURE_SIZE,
                         message, message_length) == 1) {
        success = true;
    }

    EVP_MD_CTX_free(context);
    EVP_PKEY_free(key);
    return success;
}
