#include "zbtc/chain/chainwork.h"

#include <openssl/bn.h>

#include <stddef.h>
#include <string.h>

#include "zbtc/pow/target.h"

bool zbtc_block_work_from_compact(
    uint32_t compact_target,
    uint8_t work[ZBTC_CHAINWORK_SIZE])
{
    uint8_t target_bytes[ZBTC_CHAINWORK_SIZE];
    uint8_t candidate[ZBTC_CHAINWORK_SIZE];
    BN_CTX *context = NULL;
    BIGNUM *target = NULL;
    BIGNUM *denominator = NULL;
    BIGNUM *numerator = NULL;
    BIGNUM *result = NULL;
    bool success = false;

    if (work == NULL ||
        !zbtc_compact_target_decode(compact_target, target_bytes)) {
        return false;
    }

    context = BN_CTX_new();
    target = BN_bin2bn(target_bytes, (int)sizeof(target_bytes), NULL);
    denominator = BN_new();
    numerator = BN_new();
    result = BN_new();

    if (context != NULL && target != NULL && denominator != NULL &&
        numerator != NULL && result != NULL &&
        BN_copy(denominator, target) != NULL &&
        BN_add_word(denominator, 1UL) == 1 &&
        BN_one(numerator) == 1 &&
        BN_lshift(numerator, numerator, 256) == 1 &&
        BN_div(result, NULL, numerator, denominator, context) == 1 &&
        BN_bn2binpad(result, candidate, (int)sizeof(candidate)) ==
            (int)sizeof(candidate)) {
        memcpy(work, candidate, sizeof(candidate));
        success = true;
    }

    BN_free(result);
    BN_free(numerator);
    BN_free(denominator);
    BN_free(target);
    BN_CTX_free(context);
    return success;
}

bool zbtc_chainwork_add(
    const uint8_t left[ZBTC_CHAINWORK_SIZE],
    const uint8_t right[ZBTC_CHAINWORK_SIZE],
    uint8_t sum[ZBTC_CHAINWORK_SIZE])
{
    uint8_t candidate[ZBTC_CHAINWORK_SIZE];
    unsigned int carry = 0U;
    size_t i;

    if (left == NULL || right == NULL || sum == NULL) {
        return false;
    }

    for (i = ZBTC_CHAINWORK_SIZE; i > 0U; --i) {
        const size_t position = i - 1U;
        const unsigned int value = (unsigned int)left[position] +
            (unsigned int)right[position] + carry;
        candidate[position] = (uint8_t)(value & 0xffU);
        carry = value >> 8U;
    }

    if (carry != 0U) {
        return false;
    }

    memcpy(sum, candidate, sizeof(candidate));
    return true;
}
