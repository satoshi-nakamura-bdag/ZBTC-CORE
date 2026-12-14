#ifndef ZBTC_BLOCK_MERKLE_H
#define ZBTC_BLOCK_MERKLE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_MERKLE_HASH_SIZE 32U

/*
 * Computes a Bitcoin-style duplicate-last Merkle root using SHA-256d.
 * Caller supplies scratch space for at least leaf_count hashes.
 * mutated is true when an equal pair of real sibling nodes is encountered.
 */
bool zbtc_merkle_root(
    const uint8_t (*leaves)[ZBTC_MERKLE_HASH_SIZE],
    size_t leaf_count,
    uint8_t (*scratch)[ZBTC_MERKLE_HASH_SIZE],
    size_t scratch_capacity,
    uint8_t root[ZBTC_MERKLE_HASH_SIZE],
    bool *mutated);

#endif
