#include "zbtc/transaction.h"

#include "zbtc/serialization.h"
#include "zbtc/crypto/hash.h"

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
    size_t *consumed)
{
    zbtc_reader reader;
    zbtc_transaction candidate;
    uint32_t input_count = 0U;
    uint32_t output_count = 0U;
    size_t i;
    size_t script_offset = 0U;

    if (encoded == NULL || encoded_length == 0U ||
        encoded_length > ZBTC_TX_MAX_SERIALIZED_SIZE ||
        transaction == NULL || consumed == NULL ||
        !zbtc_reader_init(&reader, encoded, encoded_length) ||
        !zbtc_reader_read_u32_le(&reader, &candidate.version) ||
        !zbtc_reader_read_u32_le(&reader, &input_count) ||
        input_count == 0U || input_count > ZBTC_TX_MAX_INPUTS ||
        (size_t)input_count > input_capacity || input_storage == NULL) {
        return false;
    }

    for (i = 0U; i < (size_t)input_count; ++i) {
        if (!zbtc_reader_read_bytes(
                &reader, input_storage[i].previous_txid, ZBTC_TX_ID_SIZE) ||
            !zbtc_reader_read_u32_le(
                &reader, &input_storage[i].previous_output_index)) {
            return false;
        }
    }

    if (!zbtc_reader_read_u32_le(&reader, &output_count) ||
        output_count == 0U || output_count > ZBTC_TX_MAX_OUTPUTS ||
        (size_t)output_count > output_capacity || output_storage == NULL) {
        return false;
    }

    for (i = 0U; i < (size_t)output_count; ++i) {
        uint32_t script_length = 0U;
        uint8_t *script_data = NULL;

        if (!zbtc_reader_read_u64_le(&reader, &output_storage[i].amount) ||
            !zbtc_reader_read_u32_le(&reader, &script_length) ||
            script_length > ZBTC_TX_MAX_SCRIPT_SIZE ||
            script_offset > script_capacity ||
            (size_t)script_length > script_capacity - script_offset) {
            return false;
        }

        if (script_length > 0U) {
            if (script_storage == NULL) {
                return false;
            }
            script_data = script_storage + script_offset;
            if (!zbtc_reader_read_bytes(
                    &reader, script_data, (size_t)script_length)) {
                return false;
            }
        }

        output_storage[i].script.data = script_data;
        output_storage[i].script.length = (size_t)script_length;
        script_offset += (size_t)script_length;
    }

    if (!zbtc_reader_read_u32_le(&reader, &candidate.lock_time) ||
        reader.offset != reader.length) {
        return false;
    }

    candidate.inputs = input_storage;
    candidate.input_count = (size_t)input_count;
    candidate.outputs = output_storage;
    candidate.output_count = (size_t)output_count;

    if (!zbtc_transaction_is_valid(&candidate)) {
        return false;
    }

    *transaction = candidate;
    *consumed = reader.offset;
    return true;
}

bool zbtc_transaction_id(
    const zbtc_transaction *transaction,
    uint8_t *serialized_scratch,
    size_t scratch_capacity,
    uint8_t transaction_id[ZBTC_TX_ID_SIZE])
{
    size_t serialized_length = 0U;

    if (serialized_scratch == NULL || transaction_id == NULL ||
        !zbtc_transaction_serialize(
            transaction, serialized_scratch, scratch_capacity,
            &serialized_length)) {
        return false;
    }

    return zbtc_sha256d(
        serialized_scratch, serialized_length, transaction_id);
}
