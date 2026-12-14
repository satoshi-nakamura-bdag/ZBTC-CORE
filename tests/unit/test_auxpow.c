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
    static const uint8_t marker[4] = {0xfaU, 0xbeU, 0x6dU, 0x6dU};
    uint8_t script_sig[46] = {0U};
    uint8_t duplicate_script[50] = {0U};
    zbtc_auxpow_commitment commitment;
    uint32_t slot;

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

    script_sig[0] = 0x01U;
    memcpy(script_sig + 1U, marker, sizeof(marker));
    memset(script_sig + 5U, 0xa5, 32U);
    script_sig[37] = 16U;
    script_sig[41] = 7U;
    script_sig[45] = 0x02U;
    assert(zbtc_auxpow_commitment_parse(
        script_sig, sizeof(script_sig), marker, &commitment));
    assert(commitment.tree_size == 16U);
    assert(commitment.nonce == 7U);
    assert(commitment.chain_root[0] == 0xa5U);
    assert(zbtc_auxpow_chain_slot(7U, UINT32_C(0x5a42), 4U, &slot));
    assert(slot == 7U);
    assert(zbtc_auxpow_chain_slot(
        UINT32_MAX, UINT32_C(0x5a42), 8U, &slot));
    assert(slot == 47U);
    assert(zbtc_auxpow_chain_slot(
        UINT32_C(123456789), 1U, 16U, &slot));
    assert(slot == 9352U);
    assert(zbtc_auxpow_chain_slot(
        42U, UINT32_C(0x5a42), 30U, &slot));
    assert(slot == UINT32_C(792458706));
    assert(zbtc_auxpow_commitment_matches_slot(
        &commitment, UINT32_C(0x5a42), 4U, 7U));
    assert(!zbtc_auxpow_commitment_matches_slot(
        &commitment, UINT32_C(0x5a42), 4U, 6U));
    assert(!zbtc_auxpow_commitment_matches_slot(
        &commitment, UINT32_C(0x5a42), 3U, 7U));
    assert(!zbtc_auxpow_chain_slot(7U, UINT32_C(0x5a42), 31U, &slot));
    assert(!zbtc_auxpow_commitment_matches_slot(
        &commitment, UINT32_C(0x5a42), 31U, 7U));
    memcpy(duplicate_script, script_sig, sizeof(script_sig));
    memcpy(duplicate_script + sizeof(script_sig) - 1U, marker, sizeof(marker));
    assert(!zbtc_auxpow_commitment_parse(
        duplicate_script, sizeof(duplicate_script), marker, &commitment));
    script_sig[37] = 15U;
    assert(!zbtc_auxpow_commitment_parse(
        script_sig, sizeof(script_sig), marker, &commitment));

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
