#include <assert.h>
#include <stdint.h>

#include "zbtc/miner/cpu.h"

int main(void)
{
    zbtc_block_header header = {0};
    zbtc_block_header original;
    uint8_t easy_target[ZBTC_POW_TARGET_SIZE];
    uint8_t impossible_target[ZBTC_POW_TARGET_SIZE] = {0};
    uint32_t found_nonce = UINT32_C(0xdeadbeef);

    for (size_t i = 0U; i < sizeof(easy_target); ++i) {
        easy_target[i] = UINT8_MAX;
    }

    header.version = 1U;
    header.timestamp = 1U;
    original = header;

    assert(zbtc_miner_scan_header_nonce(
        &header, easy_target, 123U, 1U, &found_nonce) == ZBTC_MINER_SCAN_FOUND);
    assert(found_nonce == 123U);
    assert(header.nonce == 123U);

    header = original;
    found_nonce = UINT32_C(0xdeadbeef);
    assert(zbtc_miner_scan_header_nonce(
        &header, impossible_target, 10U, 1U, &found_nonce) ==
        ZBTC_MINER_SCAN_EXHAUSTED);
    assert(header.nonce == original.nonce);
    assert(found_nonce == UINT32_C(0xdeadbeef));

    assert(zbtc_miner_scan_header_nonce(
        &header, easy_target, 0U, 0U, &found_nonce) == ZBTC_MINER_SCAN_INVALID);
    assert(zbtc_miner_scan_header_nonce(
        &header, easy_target, UINT32_MAX, 2U, &found_nonce) ==
        ZBTC_MINER_SCAN_INVALID);
    assert(zbtc_miner_scan_header_nonce(
        NULL, easy_target, 0U, 1U, &found_nonce) == ZBTC_MINER_SCAN_INVALID);

    return 0;
}
