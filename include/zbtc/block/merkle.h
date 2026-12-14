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

#define ZBTC_MERKLE_MAX_BRANCH_DEPTH 32U

/*
 * Verifies a bounded Merkle branch. The leaf index determines sibling order.
 * Branch hashes and leaf/root values use raw SHA-256d digest byte order.
 * A depth-zero branch is valid only for leaf_index zero.
 */
bool zbtc_merkle_branch_root(
    const uint8_t leaf[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t branch_depth,
    uint32_t leaf_index,
    uint8_t root[ZBTC_MERKLE_HASH_SIZE]);

#endif
