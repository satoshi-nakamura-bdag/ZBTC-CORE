#include <assert.h>
#include <stdint.h>

#include "zbtc/block/pow.h"

int main(void)
{
    zbtc_block_header header = {0};
    uint8_t pow_limit[ZBTC_POW_TARGET_SIZE];
    uint8_t tighter_limit[ZBTC_POW_TARGET_SIZE];
    uint32_t nonce;

    assert(zbtc_compact_target_decode(UINT32_C(0x207fffff), pow_limit));
    assert(zbtc_compact_target_decode(UINT32_C(0x1f00ffff), tighter_limit));

    header.version = 1U;
    header.timestamp = 1U;
    header.compact_target = UINT32_C(0x207fffff);

    for (nonce = 0U; nonce < 100U; ++nonce) {
        header.nonce = nonce;
        if (zbtc_block_header_check_pow(&header, pow_limit)) {
            break;
        }
    }
    assert(nonce < 100U);
    assert(!zbtc_block_header_check_pow(&header, tighter_limit));

    header.compact_target = UINT32_C(0x1d80ffff);
    assert(!zbtc_block_header_check_pow(&header, pow_limit));

    header.compact_target = UINT32_C(0x01010000);
    assert(!zbtc_block_header_check_pow(&header, pow_limit));

    return 0;
}
