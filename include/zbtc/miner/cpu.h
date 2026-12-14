#ifndef ZBTC_MINER_CPU_H
#define ZBTC_MINER_CPU_H

#include <stdint.h>

#include "zbtc/block/header.h"
#include "zbtc/pow/target.h"

typedef enum zbtc_miner_scan_result {
    ZBTC_MINER_SCAN_INVALID = -1,
    ZBTC_MINER_SCAN_EXHAUSTED = 0,
    ZBTC_MINER_SCAN_FOUND = 1
} zbtc_miner_scan_result;

/*
 * Searches a bounded nonce range using SHA-256d header hashes.
 * On FOUND, header->nonce and found_nonce are updated. On other results,
 * caller-owned header and found_nonce remain unchanged.
 */
zbtc_miner_scan_result zbtc_miner_scan_header_nonce(
    zbtc_block_header *header,
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint32_t start_nonce,
    uint64_t attempts,
    uint32_t *found_nonce);

#endif
