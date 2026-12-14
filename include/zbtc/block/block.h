#ifndef ZBTC_BLOCK_BLOCK_H
#define ZBTC_BLOCK_BLOCK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/block/header.h"
#include "zbtc/pow/target.h"
#include "zbtc/transaction.h"

#define ZBTC_BLOCK_MAX_TRANSACTIONS 10000U
#define ZBTC_BLOCK_MAX_SERIALIZED_SIZE 1048576U

/*
 * Checks transaction serialization bounds and the header's transaction Merkle
 * commitment. This is not full block or consensus validation: coinbase rules,
 * scripts, fees, subsidy, contextual rules, and AuxPoW are not checked here.
 *
 * Caller supplies one reusable transaction serialization buffer and two
 * arrays of at least transaction_count hashes for txids and Merkle scratch.
 */
bool zbtc_block_check_transaction_commitments(
    const zbtc_block_header *header,
    const zbtc_transaction *transactions,
    size_t transaction_count,
    uint8_t *serialized_scratch,
    size_t serialized_scratch_capacity,
    uint8_t (*transaction_ids)[ZBTC_BLOCK_HASH_SIZE],
    size_t transaction_ids_capacity,
    uint8_t (*merkle_scratch)[ZBTC_BLOCK_HASH_SIZE],
    size_t merkle_scratch_capacity);

/*
 * Performs context-free header PoW and transaction-commitment checks.
 * The caller supplies the network PoW limit and reusable scratch buffers.
 * This is not full consensus validation: it does not check coinbase rules,
 * scripts, fees, subsidy, timestamps, difficulty context, chain ancestry,
 * or AuxPoW proof attachment.
 */
bool zbtc_block_check_basic_validity(
    const zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE],
    const zbtc_transaction *transactions,
    size_t transaction_count,
    uint8_t *serialized_scratch,
    size_t serialized_scratch_capacity,
    uint8_t (*transaction_ids)[ZBTC_BLOCK_HASH_SIZE],
    size_t transaction_ids_capacity,
    uint8_t (*merkle_scratch)[ZBTC_BLOCK_HASH_SIZE],
    size_t merkle_scratch_capacity);

#endif
