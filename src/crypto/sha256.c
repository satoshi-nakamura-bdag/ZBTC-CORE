#include "zbtc/crypto/hash.h"

#include <openssl/evp.h>

bool zbtc_sha256d(
    const uint8_t *data,
    size_t data_length,
    uint8_t output[ZBTC_SHA256_SIZE])
{
    uint8_t first_hash[ZBTC_SHA256_SIZE];
    unsigned int first_length = 0U;
    unsigned int second_length = 0U;

    if ((data_length > 0U && data == NULL) || output == NULL) {
        return false;
    }

    if (EVP_Digest(
            data, data_length, first_hash, &first_length, EVP_sha256(), NULL) != 1 ||
        first_length != ZBTC_SHA256_SIZE) {
        return false;
    }

    if (EVP_Digest(
            first_hash, (size_t)first_length, output, &second_length,
            EVP_sha256(), NULL) != 1 ||
        second_length != ZBTC_SHA256_SIZE) {
        return false;
    }

    return true;
}
