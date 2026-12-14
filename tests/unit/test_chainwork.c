#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/chain/chainwork.h"

int main(void)
{
    uint8_t work[ZBTC_CHAINWORK_SIZE];
    uint8_t harder_work[ZBTC_CHAINWORK_SIZE];
    uint8_t left[ZBTC_CHAINWORK_SIZE] = {0U};
    uint8_t right[ZBTC_CHAINWORK_SIZE] = {0U};
    uint8_t sum[ZBTC_CHAINWORK_SIZE];
    uint8_t overflow_left[ZBTC_CHAINWORK_SIZE];

    assert(!zbtc_block_work_from_compact(0U, work));
    assert(zbtc_block_work_from_compact(UINT32_C(0x207fffff), work));
    assert(work[ZBTC_CHAINWORK_SIZE - 1U] == 2U);
    assert(memcmp(work, (uint8_t[ZBTC_CHAINWORK_SIZE]){0U}, 
                  ZBTC_CHAINWORK_SIZE) != 0);

    assert(zbtc_block_work_from_compact(UINT32_C(0x1f00ffff), harder_work));
    assert(harder_work[ZBTC_CHAINWORK_SIZE - 1U] >
           work[ZBTC_CHAINWORK_SIZE - 1U] ||
           memcmp(harder_work, work, ZBTC_CHAINWORK_SIZE) > 0);

    left[ZBTC_CHAINWORK_SIZE - 1U] = 1U;
    right[ZBTC_CHAINWORK_SIZE - 1U] = 2U;
    assert(zbtc_chainwork_add(left, right, sum));
    assert(sum[ZBTC_CHAINWORK_SIZE - 1U] == 3U);

    memset(overflow_left, 0xff, sizeof(overflow_left));
    assert(!zbtc_chainwork_add(overflow_left, right, sum));
    assert(!zbtc_chainwork_add(NULL, right, sum));

    return 0;
}
