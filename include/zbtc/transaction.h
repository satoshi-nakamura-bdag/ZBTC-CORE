#ifndef ZBTC_TRANSACTION_H
#define ZBTC_TRANSACTION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/bytes.h"

#define ZBTC_TX_ID_SIZE 32U
#define ZBTC_TX_MAX_INPUTS 100U
#define ZBTC_TX_MAX_OUTPUTS 100U
#define ZBTC_TX_MAX_SCRIPT_SIZE 10000U
#define ZBTC_TX_MAX_SERIALIZED_SIZE 1048576U
#define ZBTC_MAX_MONEY UINT64_C(2100000000000000)

typedef struct zbtc_tx_input {
    uint8_t previous_txid[ZBTC_TX_ID_SIZE];
    uint32_t previous_output_index;
} zbtc_tx_input;

typedef struct zbtc_tx_output {
    uint64_t amount;
    zbtc_bytes_view script;
} zbtc_tx_output;

typedef struct zbtc_transaction {
    uint32_t version;
    const zbtc_tx_input *inputs;
    size_t input_count;
    const zbtc_tx_output *outputs;
    size_t output_count;
    uint32_t lock_time;
} zbtc_transaction;

/* Draft transaction format: deterministic encoding, not consensus-final. */
bool zbtc_transaction_is_valid(const zbtc_transaction *transaction);
bool zbtc_transaction_serialize(
    const zbtc_transaction *transaction,
    uint8_t *output,
    size_t output_capacity,
    size_t *written);

/*
 * Decodes the draft format into caller-owned arrays and script storage.
 * Scratch buffers may be partially written on failure; transaction and consumed
 * are only updated after complete validation succeeds.
 */
/* Draft identifier: SHA-256d of the current draft serialization. */
bool zbtc_transaction_id(
    const zbtc_transaction *transaction,
    uint8_t *serialized_scratch,
    size_t scratch_capacity,
    uint8_t transaction_id[ZBTC_TX_ID_SIZE]);

bool zbtc_transaction_deserialize(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_tx_input *input_storage,
    size_t input_capacity,
    zbtc_tx_output *output_storage,
    size_t output_capacity,
    uint8_t *script_storage,
    size_t script_capacity,
    zbtc_transaction *transaction,
    size_t *consumed);

#endif
