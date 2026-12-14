#ifndef ZBTC_BLOCK_HEADER_H
#define ZBTC_BLOCK_HEADER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_BLOCK_HASH_SIZE 32U
#define ZBTC_BLOCK_HEADER_SERIALIZED_SIZE 80U

typedef struct zbtc_block_header {
    uint32_t version;
    uint8_t previous_block_hash[ZBTC_BLOCK_HASH_SIZE];
    uint8_t merkle_root[ZBTC_BLOCK_HASH_SIZE];
    uint32_t timestamp;
    uint32_t compact_target;
    uint32_t nonce;
} zbtc_block_header;

typedef struct zbtc_block_header_context {
    const uint8_t *expected_previous_block_hash;
    uint32_t median_time_past;
    uint32_t maximum_future_timestamp;
    uint32_t expected_compact_target;
    const uint8_t *proof_of_work_limit;
} zbtc_block_header_context;

/* Draft 80-byte header encoding; consensus rules are not finalized. */
bool zbtc_block_header_serialize(
    const zbtc_block_header *header,
    uint8_t *output,
    size_t output_capacity);

bool zbtc_block_header_deserialize(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_block_header *header);

bool zbtc_block_header_hash(
    const zbtc_block_header *header,
    uint8_t output[ZBTC_BLOCK_HASH_SIZE]);

/*
 * Contextual checks use caller-derived chain context. The caller must
 * calculate expected_compact_target and maximum_future_timestamp according
 * to the active network rules; this function does not select consensus params.
 */
bool zbtc_block_header_validate(
    const zbtc_block_header *header,
    const zbtc_block_header_context *context);

#endif
