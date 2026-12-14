#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/chain/block_index.h"

static bool bytes_are_nonzero(const uint8_t *bytes, size_t length)
{
    size_t i;

    for (i = 0U; i < length; ++i) {
        if (bytes[i] != 0U) {
            return true;
        }
    }
    return false;
}

int main(void)
{
    zbtc_block_index_entry storage[4];
    zbtc_block_index index;
    zbtc_block_header genesis = {0};
    zbtc_block_header child = {0};
    zbtc_block_header fork = {0};
    zbtc_block_index_entry found;
    uint8_t genesis_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t child_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t fork_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t output_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t expected_chainwork[ZBTC_CHAINWORK_SIZE];
    zbtc_block_header missing_parent = {0};

    assert(!zbtc_block_index_init(NULL, storage, 4U));
    assert(!zbtc_block_index_init(&index, NULL, 4U));
    assert(zbtc_block_index_init(&index, storage, 4U));

    child.version = 1U;
    child.previous_block_hash[0] = 0x99U;
    assert(!zbtc_block_index_add(&index, &child, output_hash));
    assert(index.count == 0U);

    genesis.version = 1U;
    genesis.timestamp = 100U;
    genesis.compact_target = UINT32_C(0x207fffff);
    assert(zbtc_block_index_add(&index, &genesis, genesis_hash));
    assert(index.count == 1U);
    assert(zbtc_block_index_find(&index, genesis_hash, &found));
    assert(found.height == 0U);
    assert(found.timestamp == 100U);
    assert(memcmp(found.parent_hash, (uint8_t[32]){0}, 32U) == 0);
    assert(bytes_are_nonzero(found.chainwork, sizeof(found.chainwork)));
    assert(zbtc_block_work_from_compact(
        genesis.compact_target, expected_chainwork));
    assert(memcmp(found.chainwork, expected_chainwork,
                  sizeof(expected_chainwork)) == 0);

    child.version = 1U;
    child.timestamp = 101U;
    child.compact_target = UINT32_C(0x207fffff);
    memcpy(child.previous_block_hash, genesis_hash, sizeof(genesis_hash));
    assert(zbtc_block_index_add(&index, &child, child_hash));
    assert(zbtc_block_index_find(&index, child_hash, &found));
    assert(found.height == 1U);
    assert(zbtc_chainwork_add(
        expected_chainwork, expected_chainwork, expected_chainwork));
    assert(memcmp(found.chainwork, expected_chainwork,
                  sizeof(expected_chainwork)) == 0);

    fork = child;
    fork.timestamp = 102U;
    fork.nonce = 1U;
    assert(zbtc_block_index_add(&index, &fork, fork_hash));
    assert(zbtc_block_index_find(&index, fork_hash, &found));
    assert(found.height == 1U);
    assert(memcmp(found.chainwork, expected_chainwork,
                  sizeof(expected_chainwork)) == 0);
    assert(index.count == 3U);

    assert(!zbtc_block_index_add(&index, &fork, output_hash));
    missing_parent.version = 1U;
    missing_parent.previous_block_hash[0] = 0x55U;
    assert(!zbtc_block_index_add(&index, &missing_parent, output_hash));
    assert(!zbtc_block_index_find(&index, output_hash, &found));

    return 0;
}
