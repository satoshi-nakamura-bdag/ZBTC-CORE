#include "zbtc/bitcoin/auxpow.h"

#include <string.h>

#include "zbtc/crypto/hash.h"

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
