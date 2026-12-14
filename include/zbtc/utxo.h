#ifndef ZBTC_UTXO_H
#define ZBTC_UTXO_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/transaction.h"

typedef struct zbtc_utxo_entry {
    uint8_t transaction_id[ZBTC_TX_ID_SIZE];
    uint32_t output_index;
    uint64_t amount;
} zbtc_utxo_entry;

typedef struct zbtc_utxo_set {
    zbtc_utxo_entry *entries;
    size_t count;
    size_t capacity;
} zbtc_utxo_set;

bool zbtc_utxo_set_init(zbtc_utxo_set *set, zbtc_utxo_entry *storage, size_t capacity);
bool zbtc_utxo_set_find(
    const zbtc_utxo_set *set,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE],
    uint32_t output_index,
    size_t *position);
bool zbtc_utxo_set_add(
    zbtc_utxo_set *set,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE],
    uint32_t output_index,
    uint64_t amount);

/* Applies transparent value accounting atomically; script authorization is not implemented here. */
bool zbtc_utxo_apply_transaction(
    zbtc_utxo_set *set,
    const zbtc_transaction *transaction,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE]);

#endif
