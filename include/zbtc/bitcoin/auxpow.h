#ifndef ZBTC_BITCOIN_AUXPOW_H
#define ZBTC_BITCOIN_AUXPOW_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/block/merkle.h"
#include "zbtc/pow/target.h"

#define ZBTC_AUXPOW_PARENT_HEADER_SIZE 80U
#define ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE 4U
#define ZBTC_AUXPOW_CHAIN_ROOT_SIZE 32U

typedef struct zbtc_auxpow_commitment {
    uint8_t chain_root[ZBTC_AUXPOW_CHAIN_ROOT_SIZE];
    uint32_t tree_size;
    uint32_t nonce;
} zbtc_auxpow_commitment;

/*
 * Parse one caller-selected four-byte merged-mining marker from a coinbase
 * scriptSig. The marker must occur exactly once and be followed by the
 * 32-byte chain root, tree size, and nonce, all with little-endian integers.
 * No marker value is selected by this generic parser.
 */
bool zbtc_auxpow_commitment_parse(
    const uint8_t *script_sig,
    size_t script_sig_length,
    const uint8_t marker[ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE],
    zbtc_auxpow_commitment *commitment);

/*
 * Calculate the Namecoin-reference LCG slot with 64-bit intermediates.
 * This is an explicitly parameterized primitive, not an adopted ZBTC rule.
 */
bool zbtc_auxpow_chain_slot(
    uint32_t nonce,
    uint32_t chain_id,
    uint8_t branch_height,
    uint32_t *slot);

/* Check tree size and the supplied leaf index against a caller-selected slot rule. */
bool zbtc_auxpow_commitment_matches_slot(
    const zbtc_auxpow_commitment *commitment,
    uint32_t chain_id,
    uint8_t branch_height,
    uint32_t leaf_index);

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
