#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/block/merkle.h"
#include "zbtc/crypto/hash.h"

static void hash_pair(
    const uint8_t left[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t right[ZBTC_MERKLE_HASH_SIZE],
    uint8_t output[ZBTC_MERKLE_HASH_SIZE])
{
    uint8_t pair[ZBTC_MERKLE_HASH_SIZE * 2U];

    memcpy(pair, left, ZBTC_MERKLE_HASH_SIZE);
    memcpy(pair + ZBTC_MERKLE_HASH_SIZE, right, ZBTC_MERKLE_HASH_SIZE);
    assert(zbtc_sha256d(pair, sizeof(pair), output));
}

int main(void)
{
    uint8_t leaf[ZBTC_MERKLE_HASH_SIZE] = {0U};
    uint8_t sibling0[ZBTC_MERKLE_HASH_SIZE] = {0U};
    uint8_t sibling1[ZBTC_MERKLE_HASH_SIZE] = {0U};
    uint8_t branch[2][ZBTC_MERKLE_HASH_SIZE];
    uint8_t expected[ZBTC_MERKLE_HASH_SIZE];
    uint8_t intermediate[ZBTC_MERKLE_HASH_SIZE];
    uint8_t root[ZBTC_MERKLE_HASH_SIZE];

    leaf[0] = 1U;
    sibling0[0] = 2U;
    sibling1[0] = 3U;
    memcpy(branch[0], sibling0, sizeof(sibling0));
    memcpy(branch[1], sibling1, sizeof(sibling1));

    assert(zbtc_merkle_branch_root(leaf, NULL, 0U, 0U, root));
    assert(memcmp(root, leaf, sizeof(root)) == 0);
    assert(!zbtc_merkle_branch_root(leaf, NULL, 0U, 1U, root));

    hash_pair(leaf, sibling0, intermediate);
    hash_pair(intermediate, sibling1, expected);
    assert(zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 0U, root));
    assert(memcmp(root, expected, sizeof(root)) == 0);

    hash_pair(sibling0, leaf, intermediate);
    hash_pair(intermediate, sibling1, expected);
    assert(zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 1U, root));
    assert(memcmp(root, expected, sizeof(root)) == 0);

    hash_pair(leaf, sibling0, intermediate);
    hash_pair(sibling1, intermediate, expected);
    assert(zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 2U, root));
    assert(memcmp(root, expected, sizeof(root)) == 0);

    assert(!zbtc_merkle_branch_root(
        leaf, NULL, 1U, 0U, root));
    assert(!zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 4U, root));
    assert(!zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        ZBTC_MERKLE_MAX_BRANCH_DEPTH + 1U, 0U, root));
    assert(!zbtc_merkle_branch_root(
        NULL, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 0U, root));
    assert(!zbtc_merkle_branch_root(
        leaf, (const uint8_t (*)[ZBTC_MERKLE_HASH_SIZE])branch,
        2U, 0U, NULL));

    return 0;
}
