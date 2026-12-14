#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/block/header.h"
#include "zbtc/crypto/hash.h"
#include "zbtc/pow/target.h"

int main(void)
{
    zbtc_block_header header = {0};
    zbtc_block_header decoded = {0};
    uint8_t encoded[ZBTC_BLOCK_HEADER_SERIALIZED_SIZE];
    uint8_t header_hash[ZBTC_BLOCK_HASH_SIZE];
    uint8_t expected_hash[ZBTC_BLOCK_HASH_SIZE];
    uint8_t pow_limit[ZBTC_POW_TARGET_SIZE];
    uint8_t expected_previous[ZBTC_BLOCK_HASH_SIZE];
    zbtc_block_header_context context;
    uint32_t nonce;

    header.version = 1U;
    header.previous_block_hash[0] = 0x12U;
    header.previous_block_hash[31] = 0x34U;
    header.merkle_root[0] = 0x56U;
    header.merkle_root[31] = 0x78U;
    header.timestamp = UINT32_C(1700000000);
    header.compact_target = UINT32_C(0x1d00ffff);
    header.nonce = UINT32_C(0x12345678);

    assert(zbtc_block_header_serialize(
        &header, encoded, sizeof(encoded)));
    assert(!zbtc_block_header_serialize(
        &header, encoded, sizeof(encoded) - 1U));
    assert(zbtc_block_header_deserialize(
        encoded, sizeof(encoded), &decoded));
    assert(decoded.version == header.version);
    assert(memcmp(decoded.previous_block_hash,
                  header.previous_block_hash, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(memcmp(decoded.merkle_root,
                  header.merkle_root, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(decoded.timestamp == header.timestamp);
    assert(decoded.compact_target == header.compact_target);
    assert(decoded.nonce == header.nonce);
    assert(!zbtc_block_header_deserialize(
        encoded, sizeof(encoded) - 1U, &decoded));

    assert(zbtc_sha256d(encoded, sizeof(encoded), expected_hash));
    assert(zbtc_block_header_hash(&header, header_hash));
    assert(memcmp(header_hash, expected_hash, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(!zbtc_block_header_hash(NULL, header_hash));
    assert(!zbtc_block_header_hash(&header, NULL));

    header.compact_target = UINT32_C(0x207fffff);
    assert(zbtc_compact_target_decode(header.compact_target, pow_limit));
    memcpy(expected_previous, header.previous_block_hash,
           sizeof(expected_previous));
    context.expected_previous_block_hash = expected_previous;
    context.median_time_past = header.timestamp - 1U;
    context.maximum_future_timestamp = header.timestamp + 3600U;
    context.expected_compact_target = header.compact_target;
    context.proof_of_work_limit = pow_limit;

    for (nonce = 0U; nonce < 1000U; ++nonce) {
        header.nonce = nonce;
        assert(zbtc_block_header_hash(&header, header_hash));
        if (zbtc_pow_hash_meets_target(header_hash, pow_limit)) {
            break;
        }
    }
    assert(nonce < 1000U);
    assert(zbtc_block_header_validate(&header, &context));

    expected_previous[0] ^= 1U;
    assert(!zbtc_block_header_validate(&header, &context));
    expected_previous[0] ^= 1U;

    context.median_time_past = header.timestamp;
    assert(!zbtc_block_header_validate(&header, &context));
    context.median_time_past = header.timestamp - 1U;

    context.maximum_future_timestamp = header.timestamp - 1U;
    assert(!zbtc_block_header_validate(&header, &context));
    context.maximum_future_timestamp = header.timestamp + 3600U;

    context.expected_compact_target = UINT32_C(0x1d00ffff);
    assert(!zbtc_block_header_validate(&header, &context));
    context.expected_compact_target = header.compact_target;

    memset(pow_limit, 0, sizeof(pow_limit));
    assert(!zbtc_block_header_validate(&header, &context));
    assert(zbtc_compact_target_decode(header.compact_target, pow_limit));

    header.compact_target = UINT32_C(0x1d80ffff);
    context.expected_compact_target = header.compact_target;
    assert(!zbtc_block_header_validate(&header, &context));

    header.compact_target = UINT32_C(0x01010000);
    context.expected_compact_target = header.compact_target;
    assert(zbtc_compact_target_decode(header.compact_target, pow_limit));
    assert(!zbtc_block_header_validate(&header, &context));

    assert(!zbtc_block_header_validate(NULL, &context));
    assert(!zbtc_block_header_validate(&header, NULL));
    return 0;
}
