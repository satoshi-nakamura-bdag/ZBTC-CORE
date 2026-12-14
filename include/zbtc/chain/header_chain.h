#ifndef ZBTC_CHAIN_HEADER_CHAIN_H
#define ZBTC_CHAIN_HEADER_CHAIN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/chain/block_index.h"
#include "zbtc/pow/target.h"

typedef struct zbtc_header_chain {
    zbtc_block_index index;
    uint8_t best_tip_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    bool has_best_tip;
} zbtc_header_chain;

/*
 * Initializes a bounded in-memory header chain using caller-owned storage.
 * This component selects the greatest cumulative-work branch among headers
 * that pass context-free proof-of-work checks. It does not implement
 * contextual difficulty, median-time, block-body, script, or persistence rules.
 */
bool zbtc_header_chain_init(
    zbtc_header_chain *chain,
    zbtc_block_index_entry *storage,
    size_t capacity);

/*
 * Verifies header proof of work and requires its parent to be indexed
 * (except the first, zero-parent genesis header). Accepted forks are retained.
 * The active tip is the entry with greatest cumulative work; equal-work ties
 * are resolved by lexicographically smaller block hash.
 */
bool zbtc_header_chain_accept(
    zbtc_header_chain *chain,
    const zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE],
    uint8_t accepted_hash[ZBTC_BLOCK_INDEX_HASH_SIZE]);

bool zbtc_header_chain_get_tip(
    const zbtc_header_chain *chain,
    zbtc_block_index_entry *tip);

#endif
