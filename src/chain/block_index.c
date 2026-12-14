#include "zbtc/chain/block_index.h"

#include <string.h>

static bool zbtc_block_index_hash_is_zero(
    const uint8_t hash[ZBTC_BLOCK_INDEX_HASH_SIZE])
{
    size_t i;

    for (i = 0U; i < ZBTC_BLOCK_INDEX_HASH_SIZE; ++i) {
        if (hash[i] != 0U) {
            return false;
        }
    }
    return true;
}

static size_t zbtc_block_index_find_position(
    const zbtc_block_index *index,
    const uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE])
{
    size_t i;

    for (i = 0U; i < index->count; ++i) {
        if (memcmp(index->entries[i].block_hash, block_hash,
                   ZBTC_BLOCK_INDEX_HASH_SIZE) == 0) {
            return i;
        }
    }
    return index->count;
}

bool zbtc_block_index_init(
    zbtc_block_index *index,
    zbtc_block_index_entry *storage,
    size_t capacity)
{
    if (index == NULL || (capacity > 0U && storage == NULL)) {
        return false;
    }

    index->entries = storage;
    index->count = 0U;
    index->capacity = capacity;
    return true;
}

bool zbtc_block_index_add(
    zbtc_block_index *index,
    const zbtc_block_header *header,
    uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE])
{
    uint8_t candidate_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t block_work[ZBTC_CHAINWORK_SIZE];
    zbtc_block_index_entry candidate;
    size_t parent_position;

    if (index == NULL || header == NULL || block_hash == NULL ||
        index->count > index->capacity ||
        (index->capacity > 0U && index->entries == NULL) ||
        index->count == index->capacity ||
        !zbtc_block_header_hash(header, candidate_hash) ||
        zbtc_block_index_find_position(index, candidate_hash) != index->count ||
        !zbtc_block_work_from_compact(header->compact_target, block_work)) {
        return false;
    }

    memset(&candidate, 0, sizeof(candidate));
    memcpy(candidate.block_hash, candidate_hash, sizeof(candidate_hash));
    memcpy(candidate.parent_hash, header->previous_block_hash,
           ZBTC_BLOCK_INDEX_HASH_SIZE);
    candidate.timestamp = header->timestamp;
    candidate.compact_target = header->compact_target;

    if (zbtc_block_index_hash_is_zero(header->previous_block_hash)) {
        if (index->count != 0U) {
            return false;
        }
        candidate.height = 0U;
        memcpy(candidate.chainwork, block_work, sizeof(block_work));
    } else {
        parent_position = zbtc_block_index_find_position(
            index, header->previous_block_hash);
        if (parent_position == index->count ||
            index->entries[parent_position].height == UINT32_MAX ||
            !zbtc_chainwork_add(
                index->entries[parent_position].chainwork,
                block_work,
                candidate.chainwork)) {
            return false;
        }
        candidate.height = index->entries[parent_position].height + 1U;
    }

    index->entries[index->count] = candidate;
    index->count += 1U;
    memcpy(block_hash, candidate_hash, sizeof(candidate_hash));
    return true;
}

bool zbtc_block_index_find(
    const zbtc_block_index *index,
    const uint8_t block_hash[ZBTC_BLOCK_INDEX_HASH_SIZE],
    zbtc_block_index_entry *entry)
{
    size_t position;

    if (index == NULL || block_hash == NULL || entry == NULL ||
        index->count > index->capacity ||
        (index->count > 0U && index->entries == NULL)) {
        return false;
    }

    position = zbtc_block_index_find_position(index, block_hash);
    if (position == index->count) {
        return false;
    }

    *entry = index->entries[position];
    return true;
}
