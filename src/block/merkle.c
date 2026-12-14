#include "zbtc/block/merkle.h"

#include <string.h>

#include "zbtc/base/checked.h"
#include "zbtc/crypto/hash.h"

bool zbtc_merkle_root(
    const uint8_t (*leaves)[ZBTC_MERKLE_HASH_SIZE],
    size_t leaf_count,
    uint8_t (*scratch)[ZBTC_MERKLE_HASH_SIZE],
    size_t scratch_capacity,
    uint8_t root[ZBTC_MERKLE_HASH_SIZE],
    bool *mutated)
{
    size_t bytes_required = 0U;
    size_t width;
    bool has_mutation = false;

    if (leaves == NULL || leaf_count == 0U || scratch == NULL ||
        leaf_count > scratch_capacity || root == NULL || mutated == NULL ||
        !zbtc_size_mul(leaf_count, ZBTC_MERKLE_HASH_SIZE, &bytes_required)) {
        return false;
    }

    memmove(scratch, leaves, bytes_required);
    width = leaf_count;

    while (width > 1U) {
        size_t source_index = 0U;
        size_t destination_index = 0U;

        while (source_index < width) {
            const size_t left_index = source_index;
            const size_t right_index =
                (source_index + 1U < width) ? source_index + 1U : source_index;
            uint8_t pair[ZBTC_MERKLE_HASH_SIZE * 2U];

            if (right_index != left_index &&
                memcmp(scratch[left_index], scratch[right_index],
                       ZBTC_MERKLE_HASH_SIZE) == 0) {
                has_mutation = true;
            }

            memcpy(pair, scratch[left_index], ZBTC_MERKLE_HASH_SIZE);
            memcpy(pair + ZBTC_MERKLE_HASH_SIZE,
                   scratch[right_index], ZBTC_MERKLE_HASH_SIZE);

            if (!zbtc_sha256d(pair, sizeof(pair), scratch[destination_index])) {
                return false;
            }

            source_index += (right_index == left_index) ? 1U : 2U;
            ++destination_index;
        }

        width = destination_index;
    }

    memcpy(root, scratch[0], ZBTC_MERKLE_HASH_SIZE);
    *mutated = has_mutation;
    return true;
}

bool zbtc_merkle_branch_root(
    const uint8_t leaf[ZBTC_MERKLE_HASH_SIZE],
    const uint8_t (*branch)[ZBTC_MERKLE_HASH_SIZE],
    size_t branch_depth,
    uint32_t leaf_index,
    uint8_t root[ZBTC_MERKLE_HASH_SIZE])
{
    uint8_t current[ZBTC_MERKLE_HASH_SIZE];
    size_t level;

    if (leaf == NULL || root == NULL ||
        branch_depth > ZBTC_MERKLE_MAX_BRANCH_DEPTH ||
        (branch_depth > 0U && branch == NULL) ||
        (branch_depth < 32U &&
         (uint64_t)leaf_index >= (UINT64_C(1) << branch_depth))) {
        return false;
    }

    memcpy(current, leaf, sizeof(current));

    for (level = 0U; level < branch_depth; ++level) {
        uint8_t pair[ZBTC_MERKLE_HASH_SIZE * 2U];

        if (((leaf_index >> (uint32_t)level) & UINT32_C(1)) != 0U) {
            memcpy(pair, branch[level], ZBTC_MERKLE_HASH_SIZE);
            memcpy(pair + ZBTC_MERKLE_HASH_SIZE,
                   current, ZBTC_MERKLE_HASH_SIZE);
        } else {
            memcpy(pair, current, ZBTC_MERKLE_HASH_SIZE);
            memcpy(pair + ZBTC_MERKLE_HASH_SIZE,
                   branch[level], ZBTC_MERKLE_HASH_SIZE);
        }

        if (!zbtc_sha256d(pair, sizeof(pair), current)) {
            return false;
        }
    }

    memcpy(root, current, sizeof(current));
    return true;
}
