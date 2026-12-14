#include "zbtc/transaction.h"

#include "zbtc/serialization.h"

static bool zbtc_tx_inputs_are_unique(const zbtc_transaction *transaction)
{
    size_t i;
    size_t j;

    for (i = 0U; i < transaction->input_count; ++i) {
        for (j = i + 1U; j < transaction->input_count; ++j) {
            size_t k;
            bool equal = true;
            for (k = 0U; k < ZBTC_TX_ID_SIZE; ++k) {
                if (transaction->inputs[i].previous_txid[k] !=
                    transaction->inputs[j].previous_txid[k]) {
                    equal = false;
                    break;
                }
            }
            if (equal && transaction->inputs[i].previous_output_index ==
                             transaction->inputs[j].previous_output_index) {
                return false;
            }
        }
    }
    return true;
}

bool zbtc_transaction_is_valid(const zbtc_transaction *transaction)
{
    size_t i;
    uint64_t total = 0U;

    if (transaction == NULL || transaction->inputs == NULL ||
        transaction->outputs == NULL || transaction->input_count == 0U ||
        transaction->output_count == 0U ||
        transaction->input_count > ZBTC_TX_MAX_INPUTS ||
        transaction->output_count > ZBTC_TX_MAX_OUTPUTS) {
        return false;
    }

    if (!zbtc_tx_inputs_are_unique(transaction)) {
        return false;
    }

    for (i = 0U; i < transaction->output_count; ++i) {
        const zbtc_tx_output *output = &transaction->outputs[i];

        if (output->amount == 0U || output->amount > ZBTC_MAX_MONEY ||
            !zbtc_bytes_view_is_valid(output->script) ||
            output->script.length > ZBTC_TX_MAX_SCRIPT_SIZE ||
            total > ZBTC_MAX_MONEY - output->amount) {
            return false;
        }
        total += output->amount;
    }
    return true;
}

bool zbtc_transaction_serialize(
    const zbtc_transaction *transaction,
    uint8_t *output,
    size_t output_capacity,
    size_t *written)
{
    zbtc_writer writer;
    size_t i;

    if (written == NULL || !zbtc_transaction_is_valid(transaction) ||
        output == NULL || output_capacity > ZBTC_TX_MAX_SERIALIZED_SIZE ||
        !zbtc_writer_init(&writer, output, output_capacity)) {
        return false;
    }

    if (!zbtc_writer_write_u32_le(&writer, transaction->version) ||
        !zbtc_writer_write_u32_le(&writer, (uint32_t)transaction->input_count)) {
        return false;
    }

    for (i = 0U; i < transaction->input_count; ++i) {
        if (!zbtc_writer_write_bytes(&writer,
                transaction->inputs[i].previous_txid, ZBTC_TX_ID_SIZE) ||
            !zbtc_writer_write_u32_le(
                &writer, transaction->inputs[i].previous_output_index)) {
            return false;
        }
    }

    if (!zbtc_writer_write_u32_le(&writer, (uint32_t)transaction->output_count)) {
        return false;
    }

    for (i = 0U; i < transaction->output_count; ++i) {
        const zbtc_tx_output *tx_output = &transaction->outputs[i];
        if (!zbtc_writer_write_u64_le(&writer, tx_output->amount) ||
            !zbtc_writer_write_u32_le(&writer, (uint32_t)tx_output->script.length) ||
            !zbtc_writer_write_bytes(
                &writer, tx_output->script.data, tx_output->script.length)) {
            return false;
        }
    }

    if (!zbtc_writer_write_u32_le(&writer, transaction->lock_time)) {
        return false;
    }

    *written = writer.length;
    return true;
}
