#ifndef ZBTC_BITCOIN_COINBASE_H
#define ZBTC_BITCOIN_COINBASE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_BITCOIN_TX_MAX_SIZE (4U * 1024U * 1024U)
#define ZBTC_BITCOIN_COINBASE_SCRIPT_MIN 2U
#define ZBTC_BITCOIN_COINBASE_SCRIPT_MAX 100U
#define ZBTC_BITCOIN_MAX_OUTPUTS 100000U
#define ZBTC_BITCOIN_MAX_SCRIPT_SIZE 10000U

/*
 * Parse a Bitcoin-format coinbase transaction, including optional SegWit
 * witness data, and calculate its txid from the witness-stripped encoding.
 * The caller supplies scratch storage of at least raw_length bytes.
 * This validates transaction framing and the coinbase prevout, not scripts,
 * monetary consensus, or inclusion in a parent-chain block.
 */
bool zbtc_bitcoin_coinbase_txid(
    const uint8_t *raw,
    size_t raw_length,
    uint8_t *scratch,
    size_t scratch_capacity,
    uint8_t txid[32]);

#endif
