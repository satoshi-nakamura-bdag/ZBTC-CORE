#include "zbtc/block/pow.h"

#include "zbtc/crypto/hash.h"

bool zbtc_block_header_check_pow(
    const zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE])
{
    uint8_t target[ZBTC_POW_TARGET_SIZE];
    uint8_t hash[ZBTC_BLOCK_HASH_SIZE];

    if (header == NULL || pow_limit == NULL ||
        !zbtc_compact_target_decode(header->compact_target, target) ||
        !zbtc_target_is_within_limit(target, pow_limit) ||
        !zbtc_block_header_hash(header, hash)) {
        return false;
    }

    return zbtc_pow_hash_meets_target(hash, target);
}
