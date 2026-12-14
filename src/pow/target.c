#include "zbtc/pow/target.h"

#include <string.h>

static int zbtc_target_compare(
    const uint8_t left[ZBTC_POW_TARGET_SIZE],
    const uint8_t right[ZBTC_POW_TARGET_SIZE])
{
    size_t i;

    for (i = 0U; i < ZBTC_POW_TARGET_SIZE; ++i) {
        if (left[i] < right[i]) {
            return -1;
        }
        if (left[i] > right[i]) {
            return 1;
        }
    }
    return 0;
}

bool zbtc_compact_target_decode(
    uint32_t compact,
    uint8_t target[ZBTC_POW_TARGET_SIZE])
{
    const uint32_t exponent = compact >> 24U;
    const uint32_t word = compact & UINT32_C(0x007fffff);
    uint8_t decoded[ZBTC_POW_TARGET_SIZE] = {0U};
    size_t i;

    if (target == NULL || word == 0U ||
        (compact & UINT32_C(0x00800000)) != 0U ||
        exponent > 34U ||
        (exponent > 33U && word > UINT32_C(0xff)) ||
        (exponent > 32U && word > UINT32_C(0xffff))) {
        return false;
    }

    if (exponent <= 3U) {
        const uint32_t shift = 8U * (3U - exponent);
        const uint32_t value = word >> shift;

        for (i = 0U; i < 4U; ++i) {
            decoded[ZBTC_POW_TARGET_SIZE - 1U - i] =
                (uint8_t)(value >> (8U * (uint32_t)i));
        }
    } else {
        const uint32_t byte_shift = exponent - 3U;

        for (i = 0U; i < 3U; ++i) {
            const uint32_t byte_value =
                (word >> (8U * (uint32_t)(2U - i))) & UINT32_C(0xff);
            const uint32_t position_from_right =
                byte_shift + (uint32_t)(2U - i);

            if (byte_value != 0U) {
                if (position_from_right >= ZBTC_POW_TARGET_SIZE) {
                    return false;
                }
                decoded[ZBTC_POW_TARGET_SIZE - 1U -
                        (size_t)position_from_right] = (uint8_t)byte_value;
            }
        }
    }

    {
        uint32_t canonical = 0U;
        if (!zbtc_compact_target_encode(decoded, &canonical) ||
            canonical != compact) {
            return false;
        }
    }

    memcpy(target, decoded, sizeof(decoded));
    return true;
}

bool zbtc_compact_target_encode(
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint32_t *compact)
{
    size_t first = 0U;
    size_t size;
    uint32_t word = 0U;

    if (target == NULL || compact == NULL) {
        return false;
    }

    while (first < ZBTC_POW_TARGET_SIZE && target[first] == 0U) {
        ++first;
    }
    if (first == ZBTC_POW_TARGET_SIZE) {
        return false;
    }

    size = ZBTC_POW_TARGET_SIZE - first;
    if (size <= 3U) {
        size_t i;
        for (i = first; i < ZBTC_POW_TARGET_SIZE; ++i) {
            word = (word << 8U) | (uint32_t)target[i];
        }
        word <<= 8U * (uint32_t)(3U - size);
    } else {
        word = ((uint32_t)target[first] << 16U) |
               ((uint32_t)target[first + 1U] << 8U) |
               (uint32_t)target[first + 2U];
    }

    if ((word & UINT32_C(0x00800000)) != 0U) {
        word >>= 8U;
        ++size;
    }

    if (size > 34U) {
        return false;
    }

    *compact = ((uint32_t)size << 24U) |
               (word & UINT32_C(0x007fffff));
    return true;
}

bool zbtc_target_is_within_limit(
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE])
{
    if (target == NULL || pow_limit == NULL) {
        return false;
    }
    return zbtc_target_compare(target, pow_limit) <= 0;
}

bool zbtc_pow_hash_meets_target(
    const uint8_t hash[ZBTC_POW_TARGET_SIZE],
    const uint8_t target[ZBTC_POW_TARGET_SIZE])
{
    size_t i;

    if (hash == NULL || target == NULL) {
        return false;
    }

    for (i = 0U; i < ZBTC_POW_TARGET_SIZE; ++i) {
        const uint8_t hash_byte = hash[ZBTC_POW_TARGET_SIZE - 1U - i];
        if (hash_byte < target[i]) {
            return true;
        }
        if (hash_byte > target[i]) {
            return false;
        }
    }
    return true;
}
