#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/difficulty/asert.h"

int main(void)
{
    uint8_t anchor[ZBTC_POW_TARGET_SIZE] = {0U};
    uint8_t limit[ZBTC_POW_TARGET_SIZE];
    uint8_t result[ZBTC_POW_TARGET_SIZE];

    anchor[ZBTC_POW_TARGET_SIZE - 3U] = 1U;
    memset(limit, 0xff, sizeof(limit));

    assert(zbtc_asert_calculate_target(
        anchor, limit, 1, 0U, 1U, 10U, result));
    assert(memcmp(result, anchor, sizeof(anchor)) == 0);

    assert(zbtc_asert_calculate_target(
        anchor, limit, 11, 0U, 1U, 10U, result));
    {
        uint8_t expected[ZBTC_POW_TARGET_SIZE] = {0U};
        expected[ZBTC_POW_TARGET_SIZE - 3U] = 2U;
        assert(memcmp(result, expected, sizeof(expected)) == 0);
    }

    assert(zbtc_asert_calculate_target(
        anchor, limit, -9, 0U, 1U, 10U, result));
    {
        uint8_t expected[ZBTC_POW_TARGET_SIZE] = {0U};
        expected[ZBTC_POW_TARGET_SIZE - 2U] = 0x80U;
        assert(memcmp(result, expected, sizeof(expected)) == 0);
    }

    assert(zbtc_asert_calculate_target(
        anchor, limit, 6, 0U, 1U, 10U, result));
    {
        uint8_t expected[ZBTC_POW_TARGET_SIZE] = {0U};
        expected[ZBTC_POW_TARGET_SIZE - 3U] = 1U;
        expected[ZBTC_POW_TARGET_SIZE - 2U] = 0x6aU;
        expected[ZBTC_POW_TARGET_SIZE - 1U] = 0x02U;
        assert(memcmp(result, expected, sizeof(expected)) == 0);
    }

    assert(zbtc_asert_calculate_target(
        anchor, limit, -4, 0U, 1U, 10U, result));
    {
        uint8_t expected[ZBTC_POW_TARGET_SIZE] = {0U};
        expected[ZBTC_POW_TARGET_SIZE - 3U] = 0U;
        expected[ZBTC_POW_TARGET_SIZE - 2U] = 0xb5U;
        expected[ZBTC_POW_TARGET_SIZE - 1U] = 0x01U;
        assert(memcmp(result, expected, sizeof(expected)) == 0);
    }

    assert(zbtc_asert_calculate_target(
        anchor, limit, 3, 2U, 1U, 10U, result));
    assert(memcmp(result, anchor, sizeof(anchor)) == 0);

    {
        uint8_t small_limit[ZBTC_POW_TARGET_SIZE] = {0U};
        small_limit[ZBTC_POW_TARGET_SIZE - 3U] = 1U;
        small_limit[ZBTC_POW_TARGET_SIZE - 2U] = 0x80U;
        assert(zbtc_asert_calculate_target(
            anchor, small_limit, 11, 0U, 1U, 10U, result));
        assert(memcmp(result, small_limit, sizeof(result)) == 0);
    }

    assert(zbtc_asert_calculate_target(
        anchor, limit, 2561, 0U, 1U, 10U, result));
    assert(memcmp(result, limit, sizeof(result)) == 0);

    assert(zbtc_asert_calculate_target(
        anchor, limit, -2559, 0U, 1U, 10U, result));
    {
        uint8_t minimum[ZBTC_POW_TARGET_SIZE] = {0U};
        minimum[ZBTC_POW_TARGET_SIZE - 1U] = 1U;
        assert(memcmp(result, minimum, sizeof(minimum)) == 0);
    }

    assert(!zbtc_asert_calculate_target(
        NULL, limit, 1, 0U, 1U, 10U, result));
    assert(!zbtc_asert_calculate_target(
        anchor, limit, 1, 0U, 0U, 10U, result));
    assert(!zbtc_asert_calculate_target(
        anchor, limit, 1, 0U, 1U, 0U, result));
    assert(!zbtc_asert_calculate_target(
        anchor, limit, INT64_MIN, 0U, 1U, 10U, result));
    assert(!zbtc_asert_calculate_target(
        anchor, limit, 1, UINT64_MAX, 1U, 10U, result));

    return 0;
}
