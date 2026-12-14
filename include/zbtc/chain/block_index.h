#ifndef ZBTC_CHAIN_BLOCK_INDEX_H
#define ZBTC_CHAIN_BLOCK_INDEX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/block/header.h"
#include "zbtc/chain/chainwork.h"

#define ZBTC_BLOCK_INDEX_HASH_SIZE ZBTC_BLOCK_HASH_SIZE

typedef struct zbtc_block_index_entry {
    uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t parent_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t chainwork[ZBTC_CHAINWORK_SIZE];
    uint32_t height;
    uint32_t timestamp;
    uint32_t compact_target;
} zbtc_block_index_entry;

typedef struct zbtc_block_index {
    zbtc_block_index_entry *entries;
    size_t count;
    size_t capacity;
} zbtc_block_index;

/*
 * Initializes caller-owned in-memory header-index storage.
 * This index calculates cumulative work but does not validate proof of work,
 * select an active chain, or persist data.
 */
bool zbtc_block_index_init(
    zbtc_block_index *index,
    zbtc_block_index_entry *storage,
    size_t capacity);

/*
 * Adds a header whose parent is already indexed. The first header must have
 * an all-zero previous hash and becomes height zero. Forks are retained.
 * Per-header work is derived from compact_target and added to parent work.
 * The output hash is written only on success.
 */
bool zbtc_block_index_add(
    zbtc_block_index *index,
    const zbtc_block_header *header,
    uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE]);

bool zbtc_block_index_find(
    const zbtc_block_index *index,
    const uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE],
    zbtc_block_index_entry *entry);

#endif
