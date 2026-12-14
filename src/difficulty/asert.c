#include "zbtc/difficulty/asert.h"

#include <limits.h>
#include <string.h>

#define ZBTC_ASERT_WIDE_SIZE 72U
#define ZBTC_ASERT_RADIX_BITS 16U
#define ZBTC_ASERT_RADIX UINT64_C(65536)

static int zbtc_asert_compare(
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

static bool zbtc_asert_is_zero(const uint8_t value[ZBTC_POW_TARGET_SIZE])
{
    size_t i;

    for (i = 0U; i < ZBTC_POW_TARGET_SIZE; ++i) {
        if (value[i] != 0U) {
            return false;
        }
    }
    return true;
}

static void zbtc_asert_shift_left(uint8_t value[ZBTC_ASERT_WIDE_SIZE], uint32_t bits)
{
    uint8_t shifted[ZBTC_ASERT_WIDE_SIZE] = {0U};
    const uint32_t byte_shift = bits / 8U;
    const uint32_t bit_shift = bits % 8U;
    size_t i;

    if (byte_shift >= ZBTC_ASERT_WIDE_SIZE) {
        memset(value, 0, ZBTC_ASERT_WIDE_SIZE);
        return;
    }

    for (i = (size_t)byte_shift; i < ZBTC_ASERT_WIDE_SIZE; ++i) {
        const size_t source = i - (size_t)byte_shift;
        shifted[i] = (uint8_t)((uint32_t)value[source] << bit_shift);
        if (bit_shift > 0U && source > 0U) {
            shifted[i] = (uint8_t)(shifted[i] |
                (uint8_t)(value[source - 1U] >> (8U - bit_shift)));
        }
    }
    memcpy(value, shifted, sizeof(shifted));
}

static void zbtc_asert_shift_right(uint8_t value[ZBTC_ASERT_WIDE_SIZE], uint32_t bits)
{
    uint8_t shifted[ZBTC_ASERT_WIDE_SIZE] = {0U};
    const uint32_t byte_shift = bits / 8U;
    const uint32_t bit_shift = bits % 8U;
    size_t i;

    if (byte_shift >= ZBTC_ASERT_WIDE_SIZE) {
        memset(value, 0, ZBTC_ASERT_WIDE_SIZE);
        return;
    }

    for (i = 0U; i < ZBTC_ASERT_WIDE_SIZE - (size_t)byte_shift; ++i) {
        const size_t source = i + (size_t)byte_shift;
        shifted[i] = (uint8_t)(value[source] >> bit_shift);
        if (bit_shift > 0U && source + 1U < ZBTC_ASERT_WIDE_SIZE) {
            shifted[i] = (uint8_t)(shifted[i] |
                (uint8_t)((uint32_t)value[source + 1U] << (8U - bit_shift)));
        }
    }
    memcpy(value, shifted, sizeof(shifted));
}

static bool zbtc_asert_multiply_target(
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint64_t factor,
    uint8_t wide[ZBTC_ASERT_WIDE_SIZE])
{
    uint64_t carry = 0U;
    size_t i;

    memset(wide, 0, ZBTC_ASERT_WIDE_SIZE);
    for (i = 0U; i < ZBTC_POW_TARGET_SIZE; ++i) {
        const uint64_t product =
            (uint64_t)target[ZBTC_POW_TARGET_SIZE - 1U - i] * factor + carry;
        wide[i] = (uint8_t)(product & UINT64_C(0xff));
        carry = product >> 8U;
    }

    i = ZBTC_POW_TARGET_SIZE;
    while (carry > 0U && i < ZBTC_ASERT_WIDE_SIZE) {
        wide[i] = (uint8_t)(carry & UINT64_C(0xff));
        carry >>= 8U;
        ++i;
    }
    return carry == 0U;
}

bool zbtc_asert_calculate_target(
    const uint8_t anchor_target[ZBTC_POW_TARGET_SIZE],
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE],
    int64_t time_delta,
    uint64_t height_delta,
    uint32_t target_spacing_seconds,
    uint32_t half_life_seconds,
    uint8_t next_target[ZBTC_POW_TARGET_SIZE])
{
    uint64_t block_count;
    uint64_t ideal_delta_unsigned;
    int64_t ideal_delta;
    int64_t schedule_delta;
    int64_t quotient;
    int64_t remainder;
    int64_t exponent;
    int64_t num_shifts;
    uint64_t fractional_exponent;
    uint64_t exponent_squared;
    uint64_t exponent_cubed;
    uint64_t polynomial;
    uint64_t factor;
    uint8_t wide[ZBTC_ASERT_WIDE_SIZE];
    size_t i;

    if (anchor_target == NULL || pow_limit == NULL || next_target == NULL ||
        zbtc_asert_is_zero(anchor_target) || zbtc_asert_is_zero(pow_limit) ||
        zbtc_asert_compare(anchor_target, pow_limit) > 0 ||
        target_spacing_seconds == 0U || half_life_seconds == 0U ||
        height_delta == UINT64_MAX) {
        return false;
    }

    block_count = height_delta + 1U;
    if (block_count > (uint64_t)INT64_MAX / target_spacing_seconds) {
        return false;
    }
    ideal_delta_unsigned = block_count * target_spacing_seconds;
    ideal_delta = (int64_t)ideal_delta_unsigned;

    if (time_delta < INT64_MIN + ideal_delta) {
        return false;
    }
    schedule_delta = time_delta - ideal_delta;

    quotient = schedule_delta / (int64_t)half_life_seconds;
    remainder = schedule_delta % (int64_t)half_life_seconds;

    if (quotient >= 256) {
        memcpy(next_target, pow_limit, ZBTC_POW_TARGET_SIZE);
        return true;
    }
    if (quotient <= -256) {
        memset(next_target, 0, ZBTC_POW_TARGET_SIZE);
        next_target[ZBTC_POW_TARGET_SIZE - 1U] = 1U;
        return true;
    }

    exponent = quotient * (int64_t)ZBTC_ASERT_RADIX;
    exponent += (remainder * (int64_t)ZBTC_ASERT_RADIX) /
                (int64_t)half_life_seconds;

    num_shifts = exponent / (int64_t)ZBTC_ASERT_RADIX;
    remainder = exponent % (int64_t)ZBTC_ASERT_RADIX;
    if (remainder < 0) {
        --num_shifts;
        remainder += (int64_t)ZBTC_ASERT_RADIX;
    }
    fractional_exponent = (uint64_t)remainder;

    exponent_squared = fractional_exponent * fractional_exponent;
    exponent_cubed = exponent_squared * fractional_exponent;
    polynomial =
        UINT64_C(195766423245049) * fractional_exponent +
        UINT64_C(971821376) * exponent_squared +
        UINT64_C(5127) * exponent_cubed +
        (UINT64_C(1) << 47U);
    factor = (polynomial >> 48U) + ZBTC_ASERT_RADIX;

    if (!zbtc_asert_multiply_target(anchor_target, factor, wide)) {
        return false;
    }

    if (num_shifts < 0) {
        zbtc_asert_shift_right(wide, (uint32_t)(-num_shifts));
    } else {
        zbtc_asert_shift_left(wide, (uint32_t)num_shifts);
    }
    zbtc_asert_shift_right(wide, ZBTC_ASERT_RADIX_BITS);

    for (i = ZBTC_POW_TARGET_SIZE; i < ZBTC_ASERT_WIDE_SIZE; ++i) {
        if (wide[i] != 0U) {
            memcpy(next_target, pow_limit, ZBTC_POW_TARGET_SIZE);
            return true;
        }
    }

    for (i = 0U; i < ZBTC_POW_TARGET_SIZE; ++i) {
        next_target[ZBTC_POW_TARGET_SIZE - 1U - i] = wide[i];
    }

    if (zbtc_asert_is_zero(next_target)) {
        memset(next_target, 0, ZBTC_POW_TARGET_SIZE);
        next_target[ZBTC_POW_TARGET_SIZE - 1U] = 1U;
    } else if (zbtc_asert_compare(next_target, pow_limit) > 0) {
        memcpy(next_target, pow_limit, ZBTC_POW_TARGET_SIZE);
    }

    return true;
}
