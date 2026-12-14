#include "zbtc/block/header.h"

#include <string.h>

#include "zbtc/crypto/hash.h"
#include "zbtc/pow/target.h"
#include "zbtc/serialization.h"

bool zbtc_block_header_serialize(
    const zbtc_block_header *header,
    uint8_t *output,
    size_t output_capacity)
{
    zbtc_writer writer;

    if (header == NULL || output == NULL ||
        output_capacity < ZBTC_BLOCK_HEADER_SERIALIZED_SIZE ||
        !zbtc_writer_init(&writer, output, output_capacity)) {
        return false;
    }

    return zbtc_writer_write_u32_le(&writer, header->version) &&
           zbtc_writer_write_bytes(
               &writer, header->previous_block_hash, ZBTC_BLOCK_HASH_SIZE) &&
           zbtc_writer_write_bytes(
               &writer, header->merkle_root, ZBTC_BLOCK_HASH_SIZE) &&
           zbtc_writer_write_u32_le(&writer, header->timestamp) &&
           zbtc_writer_write_u32_le(&writer, header->compact_target) &&
           zbtc_writer_write_u32_le(&writer, header->nonce) &&
           writer.length == ZBTC_BLOCK_HEADER_SERIALIZED_SIZE;
}

bool zbtc_block_header_deserialize(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_block_header *header)
{
    zbtc_reader reader;
    zbtc_block_header candidate;

    if (encoded == NULL ||
        encoded_length != ZBTC_BLOCK_HEADER_SERIALIZED_SIZE ||
        header == NULL ||
        !zbtc_reader_init(&reader, encoded, encoded_length) ||
        !zbtc_reader_read_u32_le(&reader, &candidate.version) ||
        !zbtc_reader_read_bytes(
            &reader, candidate.previous_block_hash, ZBTC_BLOCK_HASH_SIZE) ||
        !zbtc_reader_read_bytes(
            &reader, candidate.merkle_root, ZBTC_BLOCK_HASH_SIZE) ||
        !zbtc_reader_read_u32_le(&reader, &candidate.timestamp) ||
        !zbtc_reader_read_u32_le(&reader, &candidate.compact_target) ||
        !zbtc_reader_read_u32_le(&reader, &candidate.nonce) ||
        reader.offset != reader.length) {
        return false;
    }

    *header = candidate;
    return true;
}

bool zbtc_block_header_hash(
    const zbtc_block_header *header,
    uint8_t output[ZBTC_BLOCK_HASH_SIZE])
{
    uint8_t encoded[ZBTC_BLOCK_HEADER_SERIALIZED_SIZE];

    if (output == NULL ||
        !zbtc_block_header_serialize(
            header, encoded, sizeof(encoded))) {
        return false;
    }

    return zbtc_sha256d(encoded, sizeof(encoded), output);
}

bool zbtc_block_header_validate(
    const zbtc_block_header *header,
    const zbtc_block_header_context *context)
{
    uint8_t target[ZBTC_POW_TARGET_SIZE];
    uint8_t header_hash[ZBTC_BLOCK_HASH_SIZE];

    if (header == NULL || context == NULL ||
        context->expected_previous_block_hash == NULL ||
        context->proof_of_work_limit == NULL ||
        context->expected_compact_target == 0U ||
        context->maximum_future_timestamp < context->median_time_past ||
        memcmp(header->previous_block_hash,
               context->expected_previous_block_hash,
               ZBTC_BLOCK_HASH_SIZE) != 0 ||
        header->timestamp <= context->median_time_past ||
        header->timestamp > context->maximum_future_timestamp ||
        header->compact_target != context->expected_compact_target ||
        !zbtc_compact_target_decode(header->compact_target, target) ||
        !zbtc_target_is_within_limit(target, context->proof_of_work_limit) ||
        !zbtc_block_header_hash(header, header_hash) ||
        !zbtc_pow_hash_meets_target(header_hash, target)) {
        return false;
    }

    return true;
}
