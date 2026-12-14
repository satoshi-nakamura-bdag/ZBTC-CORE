#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/pow/target.h"

int main(void)
{
    static const uint8_t expected_limit[ZBTC_POW_TARGET_SIZE] = {
        0x00U, 0x00U, 0x00U, 0x00U, 0xffU, 0xffU, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
        0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U
    };
    uint8_t target[ZBTC_POW_TARGET_SIZE];
    uint8_t hash[ZBTC_POW_TARGET_SIZE] = {0U};
    uint32_t compact = 0U;

    assert(zbtc_compact_target_decode(UINT32_C(0x1d00ffff), target));
    assert(memcmp(target, expected_limit, sizeof(target)) == 0);
    assert(zbtc_compact_target_encode(target, &compact));
    assert(compact == UINT32_C(0x1d00ffff));
    assert(zbtc_target_is_within_limit(target, expected_limit));

    assert(!zbtc_compact_target_decode(UINT32_C(0x1d80ffff), target));
    assert(!zbtc_compact_target_decode(UINT32_C(0x1d000000), target));
    assert(!zbtc_compact_target_decode(UINT32_C(0x23000001), target));
    assert(!zbtc_compact_target_decode(UINT32_C(0x04000001), target));
    assert(!zbtc_compact_target_decode(UINT32_C(0x1d00ffff), NULL));
    assert(!zbtc_compact_target_encode(NULL, &compact));
    assert(!zbtc_compact_target_encode(expected_limit, NULL));

    assert(zbtc_pow_hash_meets_target(hash, expected_limit));
    memset(hash, 0xff, sizeof(hash));
    assert(!zbtc_pow_hash_meets_target(hash, expected_limit));
    assert(!zbtc_pow_hash_meets_target(NULL, expected_limit));
    assert(!zbtc_pow_hash_meets_target(hash, NULL));

    return 0;
}
