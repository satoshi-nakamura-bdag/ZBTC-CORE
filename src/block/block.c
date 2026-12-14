#include "zbtc/block/block.h"

#include <string.h>

#include "zbtc/block/merkle.h"
#include "zbtc/block/pow.h"

bool zbtc_block_check_transaction_commitments(
    const zbtc_block_header *header,
    const zbtc_transaction *transactions,
    size_t transaction_count,
    uint8_t *serialized_scratch,
    size_t serialized_scratch_capacity,
    uint8_t (*transaction_ids)[ZBTC_BLOCK_HASH_SIZE],
    size_t transaction_ids_capacity,
    uint8_t (*merkle_scratch)[ZBTC_BLOCK_HASH_SIZE],
    size_t merkle_scratch_capacity)
{
    size_t i;
    size_t total_size = 0U;
    uint8_t merkle_root[ZBTC_BLOCK_HASH_SIZE];
    bool mutated = false;

    if (header == NULL || transactions == NULL ||
        transaction_count == 0U ||
        transaction_count > ZBTC_BLOCK_MAX_TRANSACTIONS ||
        serialized_scratch == NULL ||
        serialized_scratch_capacity == 0U ||
        serialized_scratch_capacity > ZBTC_TX_MAX_SERIALIZED_SIZE ||
        transaction_ids == NULL ||
        transaction_count > transaction_ids_capacity ||
        merkle_scratch == NULL ||
        transaction_count > merkle_scratch_capacity) {
        return false;
    }

    for (i = 0U; i < transaction_count; ++i) {
        size_t serialized_length = 0U;

        if (!zbtc_transaction_serialize(
                &transactions[i],
                serialized_scratch,
                serialized_scratch_capacity,
                &serialized_length) ||
            serialized_length > ZBTC_BLOCK_MAX_SERIALIZED_SIZE - total_size ||
            !zbtc_transaction_id(
                &transactions[i],
                serialized_scratch,
                serialized_scratch_capacity,
                transaction_ids[i])) {
            return false;
        }

        total_size += serialized_length;
    }

    if (!zbtc_merkle_root(
            (const uint8_t (*)[ZBTC_BLOCK_HASH_SIZE])transaction_ids,
            transaction_count,
            merkle_scratch,
            merkle_scratch_capacity,
            merkle_root,
            &mutated) ||
        mutated) {
        return false;
    }

    return memcmp(
        merkle_root, header->merkle_root, ZBTC_BLOCK_HASH_SIZE) == 0;
}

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
    size_t merkle_scratch_capacity)
{
    if (!zbtc_block_header_check_pow(header, pow_limit)) {
        return false;
    }

    return zbtc_block_check_transaction_commitments(
        header,
        transactions,
        transaction_count,
        serialized_scratch,
        serialized_scratch_capacity,
        transaction_ids,
        transaction_ids_capacity,
        merkle_scratch,
        merkle_scratch_capacity);
}
