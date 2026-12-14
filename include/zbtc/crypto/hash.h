#ifndef ZBTC_CRYPTO_HASH_H
#define ZBTC_CRYPTO_HASH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_SHA256_SIZE 32U

/*
 * Computes SHA-256(SHA-256(data)) using the configured OpenSSL provider.
 * A zero-length input is valid with data == NULL.
 */
bool zbtc_sha256d(
    const uint8_t *data,
    size_t data_length,
    uint8_t output[ZBTC_SHA256_SIZE]);

#endif
