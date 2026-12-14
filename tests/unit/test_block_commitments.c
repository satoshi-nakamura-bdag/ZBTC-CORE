#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/block/block.h"
#include "zbtc/block/merkle.h"
#include "zbtc/block/pow.h"

int main(void)
{
    const uint8_t script[] = {0x51U};
    zbtc_tx_input input = {{0U}, 0U};
    zbtc_tx_output output = {100U, {script, sizeof(script)}};
    zbtc_transaction transaction = {1U, &input, 1U, &output, 1U, 0U};
    zbtc_transaction transactions[2];
    zbtc_block_header header = {0};
    uint8_t pow_limit[ZBTC_POW_TARGET_SIZE];
    uint8_t serialized[ZBTC_TX_MAX_SERIALIZED_SIZE];
    uint8_t txids[2][ZBTC_BLOCK_HASH_SIZE];
    uint8_t merkle_scratch[2][ZBTC_BLOCK_HASH_SIZE];
    bool mutated = false;
    uint32_t attempts;

    memset(pow_limit, 0xff, sizeof(pow_limit));
    transactions[0] = transaction;
    header.compact_target = 0x207fffffU;
    assert(zbtc_transaction_id(
        &transaction, serialized, sizeof(serialized), txids[0]));
    assert(zbtc_merkle_root(
        (const uint8_t (*)[ZBTC_BLOCK_HASH_SIZE])txids,
        1U,
        merkle_scratch,
        2U,
        header.merkle_root,
        &mutated));
    assert(!mutated);

    assert(zbtc_block_check_transaction_commitments(
        &header, transactions, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));

    header.merkle_root[0] ^= 0x01U;
    assert(!zbtc_block_check_transaction_commitments(
        &header, transactions, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));
    assert(!zbtc_block_check_transaction_commitments(
        &header, transactions, 0U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));
    assert(!zbtc_block_check_transaction_commitments(
        &header, transactions, 1U,
        serialized, sizeof(serialized),
        txids, 0U, merkle_scratch, 2U));

    header.merkle_root[0] ^= 0x01U;
    transactions[1] = transaction;
    assert(!zbtc_block_check_transaction_commitments(
        &header, transactions, 2U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));

    /* Find a header satisfying an intentionally easy test-only target. */
    for (attempts = 0U; attempts < 10000U; ++attempts) {
        if (zbtc_block_header_check_pow(&header, pow_limit)) {
            break;
        }
        ++header.nonce;
    }
    assert(attempts < 10000U);
    assert(zbtc_block_check_basic_validity(
        &header, pow_limit, &transaction, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));

    header.merkle_root[0] ^= 0x01U;
    assert(!zbtc_block_check_basic_validity(
        &header, pow_limit, &transaction, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));
    header.merkle_root[0] ^= 0x01U;

    header.compact_target = 0x01800001U;
    assert(!zbtc_block_check_basic_validity(
        &header, pow_limit, &transaction, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));
    assert(!zbtc_block_check_basic_validity(
        &header, NULL, &transaction, 1U,
        serialized, sizeof(serialized),
        txids, 2U, merkle_scratch, 2U));

    return 0;
}
