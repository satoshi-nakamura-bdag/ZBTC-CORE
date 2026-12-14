#include "zbtc/chain/header_chain.h"

#include <string.h>

#include "zbtc/block/pow.h"

bool zbtc_header_chain_init(
    zbtc_header_chain *chain,
    zbtc_block_index_entry *storage,
    size_t capacity)
{
    if (chain == NULL ||
        !zbtc_block_index_init(&chain->index, storage, capacity)) {
        return false;
    }

    memset(chain->best_tip_hash, 0, sizeof(chain->best_tip_hash));
    chain->has_best_tip = false;
    return true;
}

bool zbtc_header_chain_accept(
    zbtc_header_chain *chain,
    const zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE],
    uint8_t accepted_hash[ZBTC_BLOCK_INDEX_HASH_SIZE])
{
    zbtc_block_index_entry candidate;
    zbtc_block_index_entry current_tip;
    uint8_t candidate_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    int work_order;

    if (chain == NULL || header == NULL || pow_limit == NULL ||
        accepted_hash == NULL ||
        !zbtc_block_header_check_pow(header, pow_limit) ||
        !zbtc_block_index_add(
            &chain->index, header, candidate_hash) ||
        !zbtc_block_index_find(
            &chain->index, candidate_hash, &candidate)) {
        return false;
    }

    if (!chain->has_best_tip) {
        memcpy(chain->best_tip_hash, candidate_hash, sizeof(candidate_hash));
        chain->has_best_tip = true;
    } else {
        if (!zbtc_block_index_find(
                &chain->index, chain->best_tip_hash, &current_tip)) {
            return false;
        }

        work_order = memcmp(
            candidate.chainwork, current_tip.chainwork,
            ZBTC_CHAINWORK_SIZE);
        if (work_order > 0 ||
            (work_order == 0 &&
             memcmp(candidate_hash, chain->best_tip_hash,
                    ZBTC_BLOCK_INDEX_HASH_SIZE) < 0)) {
            memcpy(chain->best_tip_hash, candidate_hash,
                   sizeof(candidate_hash));
        }
    }

    memcpy(accepted_hash, candidate_hash, sizeof(candidate_hash));
    return true;
}

bool zbtc_header_chain_get_tip(
    const zbtc_header_chain *chain,
    zbtc_block_index_entry *tip)
{
    if (chain == NULL || tip == NULL || !chain->has_best_tip) {
        return false;
    }

    return zbtc_block_index_find(
        &chain->index, chain->best_tip_hash, tip);
}
