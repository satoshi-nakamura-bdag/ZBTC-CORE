#include "zbtc/ledger/snapshot.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "zbtc/crypto/hash.h"

static void zbtc_snapshot_write_u32(uint8_t *output, uint32_t value)
{
    output[0] = (uint8_t)(value & UINT32_C(0xff));
    output[1] = (uint8_t)((value >> 8U) & UINT32_C(0xff));
    output[2] = (uint8_t)((value >> 16U) & UINT32_C(0xff));
    output[3] = (uint8_t)((value >> 24U) & UINT32_C(0xff));
}

static void zbtc_snapshot_write_u64(uint8_t *output, uint64_t value)
{
    size_t i;
    for (i = 0U; i < 8U; ++i) {
        output[i] = (uint8_t)(value & UINT64_C(0xff));
        value >>= 8U;
    }
}

static uint32_t zbtc_snapshot_read_u32(const uint8_t *input)
{
    return (uint32_t)input[0] |
           ((uint32_t)input[1] << 8U) |
           ((uint32_t)input[2] << 16U) |
           ((uint32_t)input[3] << 24U);
}

static uint64_t zbtc_snapshot_read_u64(const uint8_t *input)
{
    uint64_t value = 0U;
    size_t i;
    for (i = 0U; i < 8U; ++i) {
        value |= (uint64_t)input[i] << (8U * i);
    }
    return value;
}

static int zbtc_snapshot_entry_compare(const void *left, const void *right)
{
    const zbtc_utxo_entry *a = left;
    const zbtc_utxo_entry *b = right;
    int key_order = memcmp(a->transaction_id, b->transaction_id, ZBTC_TX_ID_SIZE);

    if (key_order != 0) {
        return key_order;
    }
    if (a->output_index < b->output_index) {
        return -1;
    }
    if (a->output_index > b->output_index) {
        return 1;
    }
    return 0;
}

static bool zbtc_snapshot_size(size_t count, size_t *total)
{
    const size_t fixed = ZBTC_UTXO_SNAPSHOT_HEADER_SIZE +
                         ZBTC_UTXO_SNAPSHOT_CHECKSUM_SIZE;

    if (total == NULL || count > (SIZE_MAX - fixed) / ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE) {
        return false;
    }
    *total = fixed + count * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE;
    return true;
}

bool zbtc_utxo_snapshot_encode(
    const zbtc_utxo_set *set,
    zbtc_utxo_entry *scratch_entries,
    size_t scratch_capacity,
    uint8_t *output,
    size_t output_capacity,
    size_t *written)
{
    size_t total_size;
    size_t payload_size;
    size_t i;
    uint64_t total_amount = 0U;
    uint8_t checksum[ZBTC_SHA256_SIZE];

    if (set == NULL || output == NULL || written == NULL ||
        set->count > set->capacity ||
        (set->count > 0U && (set->entries == NULL || scratch_entries == NULL)) ||
        scratch_capacity < set->count ||
        !zbtc_snapshot_size(set->count, &total_size) ||
        output_capacity < total_size) {
        return false;
    }

    if (set->count > 0U) {
        memcpy(scratch_entries, set->entries, set->count * sizeof(*scratch_entries));
        qsort(scratch_entries, set->count, sizeof(*scratch_entries),
              zbtc_snapshot_entry_compare);
    }

    memcpy(output, ZBTC_UTXO_SNAPSHOT_MAGIC, 8U);
    zbtc_snapshot_write_u32(output + 8U, ZBTC_UTXO_SNAPSHOT_VERSION);
    zbtc_snapshot_write_u64(output + 12U, (uint64_t)set->count);
    payload_size = set->count * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE;

    for (i = 0U; i < set->count; ++i) {
        uint8_t *entry_output = output + ZBTC_UTXO_SNAPSHOT_HEADER_SIZE +
                                i * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE;
        const zbtc_utxo_entry *entry = &scratch_entries[i];

        if (entry->amount == 0U || entry->amount > ZBTC_MAX_MONEY ||
            (i > 0U && zbtc_snapshot_entry_compare(
                &scratch_entries[i - 1U], entry) == 0) ||
            total_amount > ZBTC_MAX_MONEY - entry->amount) {
            return false;
        }
        total_amount += entry->amount;
        memcpy(entry_output, entry->transaction_id, ZBTC_TX_ID_SIZE);
        zbtc_snapshot_write_u32(entry_output + 32U, entry->output_index);
        zbtc_snapshot_write_u64(entry_output + 36U, entry->amount);
    }

    if (!zbtc_sha256d(output, ZBTC_UTXO_SNAPSHOT_HEADER_SIZE + payload_size, checksum)) {
        return false;
    }
    memcpy(output + ZBTC_UTXO_SNAPSHOT_HEADER_SIZE + payload_size,
           checksum, sizeof(checksum));
    *written = total_size;
    return true;
}

bool zbtc_utxo_snapshot_decode(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_utxo_entry *storage,
    size_t storage_capacity,
    zbtc_utxo_set *set)
{
    uint64_t encoded_count;
    size_t count;
    size_t expected_size;
    size_t payload_size;
    size_t i;
    uint64_t total_amount = 0U;
    uint8_t checksum[ZBTC_SHA256_SIZE];

    if (encoded == NULL || set == NULL || encoded_length < ZBTC_UTXO_SNAPSHOT_HEADER_SIZE +
        ZBTC_UTXO_SNAPSHOT_CHECKSUM_SIZE ||
        memcmp(encoded, ZBTC_UTXO_SNAPSHOT_MAGIC, 8U) != 0) {
        return false;
    }
    if (zbtc_snapshot_read_u32(encoded + 8U) != ZBTC_UTXO_SNAPSHOT_VERSION) {
        return false;
    }

    encoded_count = zbtc_snapshot_read_u64(encoded + 12U);
    if (encoded_count > (uint64_t)SIZE_MAX) {
        return false;
    }
    count = (size_t)encoded_count;
    if (count > storage_capacity || (count > 0U && storage == NULL) ||
        !zbtc_snapshot_size(count, &expected_size) || encoded_length != expected_size) {
        return false;
    }

    payload_size = count * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE;
    if (!zbtc_sha256d(encoded, ZBTC_UTXO_SNAPSHOT_HEADER_SIZE + payload_size, checksum) ||
        memcmp(checksum, encoded + ZBTC_UTXO_SNAPSHOT_HEADER_SIZE + payload_size,
               sizeof(checksum)) != 0) {
        return false;
    }

    for (i = 0U; i < count; ++i) {
        const uint8_t *entry_input = encoded + ZBTC_UTXO_SNAPSHOT_HEADER_SIZE +
                                     i * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE;
        zbtc_utxo_entry *entry = &storage[i];

        memcpy(entry->transaction_id, entry_input, ZBTC_TX_ID_SIZE);
        entry->output_index = zbtc_snapshot_read_u32(entry_input + 32U);
        entry->amount = zbtc_snapshot_read_u64(entry_input + 36U);

        if (entry->amount == 0U || entry->amount > ZBTC_MAX_MONEY ||
            (i > 0U && zbtc_snapshot_entry_compare(&storage[i - 1U], entry) >= 0) ||
            total_amount > ZBTC_MAX_MONEY - entry->amount) {
            return false;
        }
        total_amount += entry->amount;
    }

    set->entries = storage;
    set->count = count;
    set->capacity = storage_capacity;
    return true;
}
