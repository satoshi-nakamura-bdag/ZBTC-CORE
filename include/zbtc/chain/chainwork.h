#ifndef ZBTC_CHAIN_CHAINWORK_H
#define ZBTC_CHAIN_CHAINWORK_H

#include <stdbool.h>
#include <stdint.h>

#define ZBTC_CHAINWORK_SIZE 32U

/* Work values use 32-byte big-endian unsigned integers. */
bool zbtc_block_work_from_compact(
    uint32_t compact_target,
    uint8_t work[ZBTC_CHAINWORK_SIZE]);

bool zbtc_chainwork_add(
    const uint8_t left[ZBTC_CHAINWORK_SIZE],
    const uint8_t right[ZBTC_CHAINWORK_SIZE],
    uint8_t sum[ZBTC_CHAINWORK_SIZE]);

#endif
