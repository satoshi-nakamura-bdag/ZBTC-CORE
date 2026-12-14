#ifndef ZBTC_LEDGER_SNAPSHOT_H
#define ZBTC_LEDGER_SNAPSHOT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/utxo.h"

#define ZBTC_UTXO_SNAPSHOT_VERSION 1U
#define ZBTC_UTXO_SNAPSHOT_HEADER_SIZE 20U
#define ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE 44U
#define ZBTC_UTXO_SNAPSHOT_CHECKSUM_SIZE 32U
#define ZBTC_UTXO_SNAPSHOT_MAGIC "ZBTCUTX1"

/*
 * Encodes a canonical, sorted UTXO snapshot.
 * scratch_entries must hold set->count entries and must not overlap set->entries.
 * output_capacity must hold the complete snapshot.
 */
bool zbtc_utxo_snapshot_encode(
    const zbtc_utxo_set *set,
    zbtc_utxo_entry *scratch_entries,
    size_t scratch_capacity,
    uint8_t *output,
    size_t output_capacity,
    size_t *written);

/*
 * Decodes and verifies a snapshot into caller-owned storage.
 * The destination set is updated only after the entire snapshot is validated.
 * Destination storage may contain partial data if validation fails.
 */
bool zbtc_utxo_snapshot_decode(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_utxo_entry *storage,
    size_t storage_capacity,
    zbtc_utxo_set *set);

#endif
