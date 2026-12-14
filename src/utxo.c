#include "zbtc/utxo.h"

#include <string.h>

static bool zbtc_utxo_key_equal(
    const zbtc_utxo_entry *entry,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE],
    uint32_t output_index)
{
    return entry->output_index == output_index &&
           memcmp(entry->transaction_id, transaction_id, ZBTC_TX_ID_SIZE) == 0;
}

bool zbtc_utxo_set_init(zbtc_utxo_set *set, zbtc_utxo_entry *storage, size_t capacity)
{
    if (set == NULL || (capacity > 0U && storage == NULL)) {
        return false;
    }
    set->entries = storage;
    set->count = 0U;
    set->capacity = capacity;
    return true;
}

bool zbtc_utxo_set_find(
    const zbtc_utxo_set *set,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE],
    uint32_t output_index,
    size_t *position)
{
    size_t i;

    if (set == NULL || transaction_id == NULL || position == NULL ||
        set->count > set->capacity || (set->count > 0U && set->entries == NULL)) {
        return false;
    }

    for (i = 0U; i < set->count; ++i) {
        if (zbtc_utxo_key_equal(&set->entries[i], transaction_id, output_index)) {
            *position = i;
            return true;
        }
    }
    return false;
}

bool zbtc_utxo_set_add(
    zbtc_utxo_set *set,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE],
    uint32_t output_index,
    uint64_t amount)
{
    size_t position = 0U;

    if (set == NULL || transaction_id == NULL || amount == 0U ||
        amount > ZBTC_MAX_MONEY || set->count >= set->capacity ||
        (set->capacity > 0U && set->entries == NULL) ||
        zbtc_utxo_set_find(set, transaction_id, output_index, &position)) {
        return false;
    }

    memcpy(set->entries[set->count].transaction_id, transaction_id, ZBTC_TX_ID_SIZE);
    set->entries[set->count].output_index = output_index;
    set->entries[set->count].amount = amount;
    ++set->count;
    return true;
}

bool zbtc_utxo_apply_transaction(
    zbtc_utxo_set *set,
    const zbtc_transaction *transaction,
    const uint8_t transaction_id[ZBTC_TX_ID_SIZE])
{
    size_t i;
    uint64_t input_total = 0U;
    uint64_t output_total = 0U;
    size_t found_positions[ZBTC_TX_MAX_INPUTS];
    size_t removals = 0U;

    if (set == NULL || transaction_id == NULL ||
        !zbtc_transaction_is_valid(transaction) ||
        set->count > set->capacity || (set->count > 0U && set->entries == NULL)) {
        return false;
    }

    for (i = 0U; i < transaction->input_count; ++i) {
        size_t position = 0U;
        const zbtc_tx_input *input = &transaction->inputs[i];
        if (!zbtc_utxo_set_find(
                set, input->previous_txid, input->previous_output_index, &position)) {
            return false;
        }
        if (input_total > ZBTC_MAX_MONEY - set->entries[position].amount) {
            return false;
        }
        input_total += set->entries[position].amount;
        found_positions[i] = position;
        ++removals;
    }

    for (i = 0U; i < transaction->output_count; ++i) {
        if (output_total > ZBTC_MAX_MONEY - transaction->outputs[i].amount) {
            return false;
        }
        output_total += transaction->outputs[i].amount;
    }

    if (output_total > input_total ||
        transaction->output_count > set->capacity ||
        set->count - removals > set->capacity - transaction->output_count) {
        return false;
    }

    for (i = 0U; i < transaction->output_count; ++i) {
        size_t position = 0U;
        if (zbtc_utxo_set_find(set, transaction_id, (uint32_t)i, &position)) {
            return false;
        }
    }

    for (i = 0U; i < transaction->input_count; ++i) {
        size_t position = found_positions[i];
        --set->count;
        if (position != set->count) {
            set->entries[position] = set->entries[set->count];
        }
        {
            size_t j;
            for (j = i + 1U; j < transaction->input_count; ++j) {
                if (found_positions[j] == set->count) {
                    found_positions[j] = position;
                } else if (found_positions[j] == position) {
                    found_positions[j] = set->count;
                }
            }
        }
    }

    for (i = 0U; i < transaction->output_count; ++i) {
        (void)zbtc_utxo_set_add(
            set, transaction_id, (uint32_t)i, transaction->outputs[i].amount);
    }
    return true;
}
