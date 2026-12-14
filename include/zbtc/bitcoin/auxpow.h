#ifndef ZBTC_BITCOIN_AUXPOW_H
#define ZBTC_BITCOIN_AUXPOW_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/block/merkle.h"
#include "zbtc/pow/target.h"

#define ZBTC_AUXPOW_PARENT_HEADER_SIZE 80U

/*
 * Verify the two Merkle paths used by a merged-mining proof.
 * The caller supplies the expected roots obtained from the parsed parent
 * header and coinbase commitment. This function does not interpret or freeze
 * any chain identifier, commitment marker, slot rule, or proof serialization.
 */
bool zbtc_auxpow_verify_merkle_paths(
    const uint8_t child_hash[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*aux_branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t aux_branch_depth,
    uint32_t aux_leaf_index,
    const uint8_t expected_aux_root[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t parent_coinbase_txid[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*parent_coinbase_branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t parent_coinbase_branch_depth,
    const uint8_t parent_header_merkle_root[ZBTC_MERKLE_HASH_SIZE]);

/*
 * Hash an exact 80-byte parent header and test it against the child-chain
 * target. The target is a 32-byte big-endian integer; hash bytes use the
 * Bitcoin-style little-endian integer interpretation documented by target.h.
 */
bool zbtc_auxpow_parent_header_meets_target(
    const uint8_t parent_header[ZBTC_AUXPOW_PARENT_HEADER_SIZE],
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint8_t parent_hash[ZBTC_POW_TARGET_SIZE]);

#endif
