#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/block/header.h"
#include "zbtc/crypto/hash.h"\n#include "zbtc/pow/target.h"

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
    assert(!zbtc_block_header_serialize(&header, encoded, sizeof(encoded) - 1U));
    assert(zbtc_block_header_deserialize(encoded, sizeof(encoded), &decoded));
    assert(decoded.version == header.version);
    assert(memcmp(decoded.previous_block_hash,
                  header.previous_block_hash, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(memcmp(decoded.merkle_root, header.merkle_root, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(decoded.timestamp == header.timestamp);
    assert(decoded.compact_target == header.compact_target);
    assert(decoded.nonce == header.nonce);
    assert(!zbtc_block_header_deserialize(encoded, sizeof(encoded) - 1U, &decoded));

    assert(zbtc_sha256d(encoded, sizeof(encoded), expected_hash));
    assert(zbtc_block_header_hash(&header, header_hash));
    assert(memcmp(header_hash, expected_hash, ZBTC_BLOCK_HASH_SIZE) == 0);
    assert(!zbtc_block_header_hash(NULL, header_hash));
    assert(!zbtc_block_header_hash(&header, NULL));
    return 0;
}
