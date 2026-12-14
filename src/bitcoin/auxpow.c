#include "zbtc/bitcoin/auxpow.h"

#include <string.h>

#include "zbtc/crypto/hash.h"

static uint32_t read_u32_le(const uint8_t bytes[4])
{
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8U) |
           ((uint32_t)bytes[2] << 16U) |
           ((uint32_t)bytes[3] << 24U);
}

bool zbtc_auxpow_commitment_parse(
    const uint8_t *script_sig,
    size_t script_sig_length,
    const uint8_t marker[ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE],
    zbtc_auxpow_commitment *commitment)
{
    size_t marker_offset = 0U;
    size_t marker_count = 0U;
    size_t i;
    zbtc_auxpow_commitment candidate;

    if (script_sig == NULL || marker == NULL || commitment == NULL ||
        script_sig_length < ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE +
            ZBTC_AUXPOW_CHAIN_ROOT_SIZE + 8U) {
        return false;
    }

    for (i = 0U; i <= script_sig_length - ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE; ++i) {
        if (memcmp(script_sig + i, marker,
                   ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE) == 0) {
            marker_offset = i;
            ++marker_count;
        }
    }

    if (marker_count != 1U ||
        marker_offset > script_sig_length -
            (ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE +
             ZBTC_AUXPOW_CHAIN_ROOT_SIZE + 8U)) {
        return false;
    }

    memcpy(candidate.chain_root,
           script_sig + marker_offset + ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE,
           ZBTC_AUXPOW_CHAIN_ROOT_SIZE);
    candidate.tree_size = read_u32_le(
        script_sig + marker_offset + ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE +
        ZBTC_AUXPOW_CHAIN_ROOT_SIZE);
    candidate.nonce = read_u32_le(
        script_sig + marker_offset + ZBTC_AUXPOW_COMMITMENT_MARKER_SIZE +
        ZBTC_AUXPOW_CHAIN_ROOT_SIZE + 4U);

    if (candidate.tree_size == 0U ||
        (candidate.tree_size & (candidate.tree_size - 1U)) != 0U) {
        return false;
    }

    *commitment = candidate;
    return true;
}

bool zbtc_auxpow_chain_slot(
    uint32_t nonce,
    uint32_t chain_id,
    uint8_t branch_height,
    uint32_t *slot)
{
    uint64_t modulus;
    uint64_t value;

    if (slot == NULL || branch_height > 31U) {
        return false;
    }

    modulus = UINT64_C(1) << branch_height;
    value = (uint64_t)nonce;
    value = (value * UINT64_C(1103515245) + UINT64_C(12345)) % modulus;
    value = (value + (uint64_t)chain_id) % modulus;
    value = (value * UINT64_C(1103515245) + UINT64_C(12345)) % modulus;

    *slot = (uint32_t)value;
    return true;
}

bool zbtc_auxpow_commitment_matches_slot(
    const zbtc_auxpow_commitment *commitment,
    uint32_t chain_id,
    uint8_t branch_height,
    uint32_t leaf_index)
{
    uint32_t expected_slot;
    uint64_t expected_tree_size;

    if (commitment == NULL || branch_height > 31U) {
        return false;
    }

    expected_tree_size = UINT64_C(1) << branch_height;
    if ((uint64_t)commitment->tree_size != expected_tree_size ||
        !zbtc_auxpow_chain_slot(
            commitment->nonce, chain_id, branch_height, &expected_slot)) {
        return false;
    }

    return leaf_index == expected_slot;
}

bool zbtc_auxpow_verify_merkle_paths(
    const uint8_t child_hash[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*aux_branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t aux_branch_depth,
    uint32_t aux_leaf_index,
    const uint8_t expected_aux_root[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t parent_coinbase_txid[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*parent_coinbase_branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t parent_coinbase_branch_depth,
    const uint8_t parent_header_merkle_root[ZBTC_MERKLE_HASH_SIZE])
{
    uint8_t aux_root[ZBTC_MERKLE_HASH_SIZE];
    uint8_t parent_root[ZBTC_MERKLE_HASH_SIZE];

    if (child_hash == NULL || expected_aux_root == NULL ||
        parent_coinbase_txid == NULL || parent_header_merkle_root == NULL ||
        !zbtc_merkle_branch_root(
            child_hash, aux_branch, aux_branch_depth,
            aux_leaf_index, aux_root) ||
        !zbtc_merkle_branch_root(
            parent_coinbase_txid, parent_coinbase_branch,
            parent_coinbase_branch_depth, 0U, parent_root)) {
        return false;
    }

    return memcmp(aux_root, expected_aux_root, sizeof(aux_root)) == 0 &&
           memcmp(parent_root, parent_header_merkle_root,
                  sizeof(parent_root)) == 0;
}

bool zbtc_auxpow_parent_header_meets_target(
    const uint8_t parent_header[ZBTC_AUXPOW_PARENT_HEADER_SIZE],
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint8_t parent_hash[ZBTC_POW_TARGET_SIZE])
{
    uint8_t calculated_hash[ZBTC_POW_TARGET_SIZE];

    if (parent_header == NULL || target == NULL || parent_hash == NULL ||
        !zbtc_sha256d(
            parent_header, ZBTC_AUXPOW_PARENT_HEADER_SIZE,
            calculated_hash) ||
        !zbtc_pow_hash_meets_target(calculated_hash, target)) {
        return false;
    }

    memcpy(parent_hash, calculated_hash, sizeof(calculated_hash));
    return true;
}
