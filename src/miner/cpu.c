#include "zbtc/miner/cpu.h"

#include <limits.h>

#include "zbtc/crypto/hash.h"

zbtc_miner_scan_result zbtc_miner_scan_header_nonce(
    zbtc_block_header *header,
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint32_t start_nonce,
    uint64_t attempts,
    uint32_t *found_nonce)
{
    uint64_t offset;

    if (header == NULL || target == NULL || found_nonce == NULL ||
        attempts == 0U ||
        attempts > (uint64_t)UINT32_MAX - (uint64_t)start_nonce + UINT64_C(1)) {
        return ZBTC_MINER_SCAN_INVALID;
    }

    for (offset = 0U; offset < attempts; ++offset) {
        zbtc_block_header candidate = *header;
        uint8_t hash[ZBTC_BLOCK_HASH_SIZE];
        const uint32_t nonce = (uint32_t)((uint64_t)start_nonce + offset);

        candidate.nonce = nonce;
        if (!zbtc_block_header_hash(&candidate, hash)) {
            return ZBTC_MINER_SCAN_INVALID;
        }
        if (zbtc_pow_hash_meets_target(hash, target)) {
            header->nonce = nonce;
            *found_nonce = nonce;
            return ZBTC_MINER_SCAN_FOUND;
        }
    }

    return ZBTC_MINER_SCAN_EXHAUSTED;
}
