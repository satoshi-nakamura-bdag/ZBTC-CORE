#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/block/merkle.h"
#include "zbtc/crypto/hash.h"

int main(void)
{
    uint8_t leaves[4][ZBTC_MERKLE_HASH_SIZE] = {{0U}};
    uint8_t scratch[4][ZBTC_MERKLE_HASH_SIZE];
    uint8_t root[ZBTC_MERKLE_HASH_SIZE];
    uint8_t pair[ZBTC_MERKLE_HASH_SIZE * 2U];
    uint8_t expected[ZBTC_MERKLE_HASH_SIZE];
    bool mutated = true;

    leaves[0][0] = 1U;
    leaves[1][0] = 2U;
    leaves[2][0] = 3U;
    leaves[3][0] = 4U;

    assert(zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        1U, scratch, 4U, root, &mutated));
    assert(memcmp(root, leaves[0], ZBTC_MERKLE_HASH_SIZE) == 0);
    assert(!mutated);

    memcpy(pair, leaves[0], ZBTC_MERKLE_HASH_SIZE);
    memcpy(pair + ZBTC_MERKLE_HASH_SIZE, leaves[1], ZBTC_MERKLE_HASH_SIZE);
    assert(zbtc_sha256d(pair, sizeof(pair), expected));
    assert(zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        2U, scratch, 4U, root, &mutated));
    assert(memcmp(root, expected, ZBTC_MERKLE_HASH_SIZE) == 0);
    assert(!mutated);

    assert(zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        3U, scratch, 4U, root, &mutated));
    assert(!mutated);

    memcpy(leaves[1], leaves[0], ZBTC_MERKLE_HASH_SIZE);
    assert(zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        4U, scratch, 4U, root, &mutated));
    assert(mutated);

    assert(!zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        0U, scratch, 4U, root, &mutated));
    assert(!zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        4U, scratch, 3U, root, &mutated));
    assert(!zbtc_merkle_root(
        NULL, 1U, scratch, 4U, root, &mutated));
    assert(!zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])leaves,
        1U, scratch, 4U, NULL, &mutated));
    return 0;
}
