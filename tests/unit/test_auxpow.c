#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/bitcoin/auxpow.h"
#include "zbtc/crypto/hash.h"

int main(void)
{
    uint8_t child_hash[32] = {0U};
    uint8_t coinbase_txid[32] = {0U};
    uint8_t aux_root[32];
    uint8_t parent_root[32];
    uint8_t parent_header[ZBTC_AUXPOW_PARENT_HEADER_SIZE] = {0U};
    uint8_t target[ZBTC_POW_TARGET_SIZE];
    uint8_t parent_hash[ZBTC_POW_TARGET_SIZE];
    uint8_t expected_hash[ZBTC_POW_TARGET_SIZE];

    child_hash[0] = 0x11U;
    coinbase_txid[0] = 0x22U;
    memcpy(aux_root, child_hash, sizeof(aux_root));
    memcpy(parent_root, coinbase_txid, sizeof(parent_root));

    assert(zbtc_auxpow_verify_merkle_paths(
        child_hash, NULL, 0U, 0U, aux_root,
        coinbase_txid, NULL, 0U, parent_root));
    assert(!zbtc_auxpow_verify_merkle_paths(
        child_hash, NULL, 0U, 0U, coinbase_txid,
        coinbase_txid, NULL, 0U, parent_root));
    assert(!zbtc_auxpow_verify_merkle_paths(
        child_hash, NULL, 0U, 0U, aux_root,
        coinbase_txid, NULL, 0U, aux_root));
    assert(!zbtc_auxpow_verify_merkle_paths(
        child_hash, NULL, 1U, 0U, aux_root,
        coinbase_txid, NULL, 0U, parent_root));

    memset(target, 0xff, sizeof(target));
    assert(zbtc_sha256d(parent_header, sizeof(parent_header), expected_hash));
    assert(zbtc_auxpow_parent_header_meets_target(
        parent_header, target, parent_hash));
    assert(memcmp(parent_hash, expected_hash, sizeof(parent_hash)) == 0);

    memset(target, 0, sizeof(target));
    assert(!zbtc_auxpow_parent_header_meets_target(
        parent_header, target, parent_hash));
    assert(!zbtc_auxpow_parent_header_meets_target(
        NULL, target, parent_hash));
    assert(!zbtc_auxpow_parent_header_meets_target(
        parent_header, NULL, parent_hash));
    assert(!zbtc_auxpow_parent_header_meets_target(
        parent_header, target, NULL));

    return 0;
}
