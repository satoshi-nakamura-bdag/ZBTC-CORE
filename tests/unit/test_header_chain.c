#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/chain/header_chain.h"

static void mine_header(
    zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE])
{
    uint32_t nonce;

    for (nonce = 0U; nonce < UINT32_MAX; ++nonce) {
        header->nonce = nonce;
        if (zbtc_block_header_check_pow(header, pow_limit)) {
            return;
        }
    }
    assert(false);
}

int main(void)
{
    zbtc_block_index_entry storage[8];
    zbtc_header_chain chain;
    zbtc_block_header genesis = {0};
    zbtc_block_header first_child = {0};
    zbtc_block_header competing_child = {0};
    zbtc_block_header higher_work_child = {0};
    zbtc_block_index_entry tip;
    uint8_t pow_limit[ZBTC_POW_TARGET_SIZE];
    uint8_t genesis_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t first_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t competing_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t higher_work_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t accepted_hash[ZBTC_BLOCK_INDEX_HASH_SIZE];
    uint8_t invalid_limit[ZBTC_POW_TARGET_SIZE] = {0};

    assert(!zbtc_header_chain_init(NULL, storage, 8U));
    assert(!zbtc_header_chain_init(&chain, NULL, 8U));
    assert(zbtc_header_chain_init(&chain, storage, 8U));
    assert(!zbtc_header_chain_get_tip(&chain, &tip));
    assert(zbtc_compact_target_decode(UINT32_C(0x207fffff), pow_limit));

    genesis.version = 1U;
    genesis.timestamp = 100U;
    genesis.compact_target = UINT32_C(0x207fffff);
    mine_header(&genesis, pow_limit);
    assert(zbtc_header_chain_accept(
        &chain, &genesis, pow_limit, genesis_hash));
    assert(memcmp(genesis_hash, (uint8_t[32]){0}, 32U) != 0);
    assert(zbtc_header_chain_get_tip(&chain, &tip));
    assert(tip.height == 0U);
    assert(memcmp(tip.block_hash, genesis_hash, 32U) == 0);

    first_child.version = 1U;
    first_child.timestamp = 101U;
    first_child.compact_target = UINT32_C(0x207fffff);
    memcpy(first_child.previous_block_hash, genesis_hash, 32U);
    mine_header(&first_child, pow_limit);
    assert(zbtc_header_chain_accept(
        &chain, &first_child, pow_limit, first_hash));
    assert(zbtc_header_chain_get_tip(&chain, &tip));
    assert(tip.height == 1U);
    assert(memcmp(tip.block_hash, first_hash, 32U) == 0);

    competing_child = first_child;
    competing_child.nonce = 0U;
    competing_child.timestamp = 102U;
    competing_child.merkle_root[0] = 1U;
    mine_header(&competing_child, pow_limit);
    assert(zbtc_header_chain_accept(
        &chain, &competing_child, pow_limit, competing_hash));
    assert(memcmp(first_hash, competing_hash, 32U) != 0);
    assert(chain.index.count == 3U);
    assert(zbtc_header_chain_get_tip(&chain, &tip));
    assert(tip.height == 1U);
    assert(memcmp(tip.block_hash, first_hash, 32U) == 0 ||
           memcmp(tip.block_hash, competing_hash, 32U) == 0);

    higher_work_child = first_child;
    higher_work_child.timestamp = 103U;
    higher_work_child.compact_target = UINT32_C(0x1f7fffff);
    mine_header(&higher_work_child, pow_limit);
    assert(zbtc_header_chain_accept(
        &chain, &higher_work_child, pow_limit, higher_work_hash));
    assert(zbtc_header_chain_get_tip(&chain, &tip));
    assert(tip.height == 1U);
    assert(memcmp(tip.block_hash, higher_work_hash, 32U) == 0);

    assert(!zbtc_header_chain_accept(
        &chain, &genesis, pow_limit, accepted_hash));
    assert(!zbtc_header_chain_accept(
        &chain, &first_child, invalid_limit, accepted_hash));
    assert(chain.index.count == 4U);

    return 0;
}
