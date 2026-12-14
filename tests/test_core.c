#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/bytes.h"
#include "zbtc/crypto/hash.h"
#include "zbtc/serialization.h"
#include "zbtc/transaction.h"
#include "zbtc/utxo.h"
#include "zbtc/version.h"

int main(void)
{
    const uint8_t sample[] = {0x5aU, 0x42U, 0x54U, 0x43U};
    const zbtc_bytes_view valid = {sample, sizeof(sample)};
    const zbtc_bytes_view empty = {NULL, 0U};
    const zbtc_bytes_view invalid = {NULL, 1U};
    uint8_t encoded[13] = {0U};
    uint8_t marker = 0U;
    uint32_t amount = 0U;
    uint64_t nonce = 0U;
    zbtc_writer writer;
    zbtc_reader reader;

    assert(zbtc_bytes_view_is_valid(valid));
    assert(zbtc_bytes_view_is_valid(empty));
    assert(!zbtc_bytes_view_is_valid(invalid));
    assert(zbtc_version() != NULL);

    assert(zbtc_writer_init(&writer, encoded, sizeof(encoded)));
    assert(zbtc_writer_write_u8(&writer, UINT8_C(0xa5)));
    assert(zbtc_writer_write_u32_le(&writer, UINT32_C(0x78563412)));
    assert(zbtc_writer_write_u64_le(&writer, UINT64_C(0x0123456789abcdef)));
    assert(writer.length == sizeof(encoded));
    assert(!zbtc_writer_write_u8(&writer, UINT8_C(0xff)));

    assert(zbtc_reader_init(&reader, encoded, sizeof(encoded)));
    assert(zbtc_reader_read_u8(&reader, &marker));
    assert(zbtc_reader_read_u32_le(&reader, &amount));
    assert(zbtc_reader_read_u64_le(&reader, &nonce));
    assert(marker == UINT8_C(0xa5));
    assert(amount == UINT32_C(0x78563412));
    assert(nonce == UINT64_C(0x0123456789abcdef));
    assert(reader.offset == sizeof(encoded));
    assert(!zbtc_reader_read_u8(&reader, &marker));

    assert(!zbtc_writer_init(NULL, encoded, sizeof(encoded)));
    assert(!zbtc_writer_init(&writer, NULL, sizeof(encoded)));
    assert(!zbtc_reader_init(&reader, NULL, 1U));

    {
        const uint8_t txid_a[ZBTC_TX_ID_SIZE] = {1U};
        const uint8_t txid_b[ZBTC_TX_ID_SIZE] = {2U};
        const uint8_t script[] = {0x51U};
        const zbtc_tx_input tx_inputs[2] = {
            {{1U}, 0U},
            {{2U}, 1U}
        };
        const zbtc_tx_output tx_outputs[2] = {
            {UINT64_C(50000000), {script, sizeof(script)}},
            {UINT64_C(25000000), {script, sizeof(script)}}
        };
        zbtc_transaction tx = {
            1U, tx_inputs, 2U, tx_outputs, 2U, 0U
        };
        uint8_t tx_encoded[256];
        static uint8_t oversized_tx_buffer[ZBTC_TX_MAX_SERIALIZED_SIZE + 1U];
        size_t tx_written = 0U;
        size_t oversized_tx_written = 0U;
        (void)txid_a;
        (void)txid_b;
        assert(zbtc_transaction_is_valid(&tx));
        assert(zbtc_transaction_serialize(
            &tx, tx_encoded, sizeof(tx_encoded), &tx_written));
        assert(tx_written > 0U);
        assert(zbtc_transaction_serialize(
            &tx, oversized_tx_buffer, sizeof(oversized_tx_buffer),
            &oversized_tx_written));
        assert(oversized_tx_written == tx_written);
        {
            uint8_t transaction_id[ZBTC_TX_ID_SIZE];
            uint8_t expected_id[ZBTC_TX_ID_SIZE];
            assert(zbtc_sha256d(tx_encoded, tx_written, expected_id));
            assert(zbtc_transaction_id(
                &tx, tx_encoded, sizeof(tx_encoded), transaction_id));
            assert(memcmp(transaction_id, expected_id, ZBTC_TX_ID_SIZE) == 0);
            assert(!zbtc_transaction_id(
                &tx, NULL, sizeof(tx_encoded), transaction_id));
            assert(!zbtc_transaction_id(
                &tx, tx_encoded, sizeof(tx_encoded), NULL));
        }
        {
            zbtc_tx_input decoded_inputs[2];
            zbtc_tx_output decoded_outputs[2];
            uint8_t decoded_scripts[2];
            zbtc_transaction decoded;
            uint8_t reencoded[256];
            size_t consumed = 0U;
            size_t reencoded_length = 0U;

            assert(zbtc_transaction_deserialize(
                tx_encoded, tx_written,
                decoded_inputs, 2U,
                decoded_outputs, 2U,
                decoded_scripts, sizeof(decoded_scripts),
                &decoded, &consumed));
            assert(consumed == tx_written);
            assert(decoded.version == tx.version);
            assert(decoded.input_count == tx.input_count);
            assert(decoded.output_count == tx.output_count);
            assert(decoded.outputs[0].amount == tx.outputs[0].amount);
            assert(decoded.outputs[0].script.length == sizeof(script));
            assert(decoded.outputs[0].script.data[0] == script[0]);
            assert(zbtc_transaction_serialize(
                &decoded, reencoded, sizeof(reencoded), &reencoded_length));
            assert(reencoded_length == tx_written);
            assert(memcmp(reencoded, tx_encoded, tx_written) == 0);
            consumed = 77U;
            assert(!zbtc_transaction_deserialize(
                tx_encoded, tx_written - 1U,
                decoded_inputs, 2U,
                decoded_outputs, 2U,
                decoded_scripts, sizeof(decoded_scripts),
                &decoded, &consumed));
            assert(consumed == 77U);

            {
                uint8_t malformed[256];
                memcpy(malformed, tx_encoded, tx_written);
                malformed[80] = 101U;
                malformed[81] = 0U;
                malformed[82] = 0U;
                malformed[83] = 0U;
                assert(!zbtc_transaction_deserialize(
                    malformed, tx_written,
                    decoded_inputs, 2U,
                    decoded_outputs, 2U,
                    decoded_scripts, sizeof(decoded_scripts),
                    &decoded, &consumed));

                memcpy(malformed, tx_encoded, tx_written);
                malformed[92] = 0x11U;
                malformed[93] = 0x27U;
                malformed[94] = 0U;
                malformed[95] = 0U;
                assert(!zbtc_transaction_deserialize(
                    malformed, tx_written,
                    decoded_inputs, 2U,
                    decoded_outputs, 2U,
                    decoded_scripts, sizeof(decoded_scripts),
                    &decoded, &consumed));

                memcpy(malformed, tx_encoded, tx_written);
                malformed[tx_written] = 0U;
                assert(!zbtc_transaction_deserialize(
                    malformed, tx_written + 1U,
                    decoded_inputs, 2U,
                    decoded_outputs, 2U,
                    decoded_scripts, sizeof(decoded_scripts),
                    &decoded, &consumed));
            }
        }
        tx.inputs = NULL;
        assert(!zbtc_transaction_is_valid(&tx));
        tx.inputs = tx_inputs;
        {
            const zbtc_tx_input duplicate_inputs[2] = {
                {{3U}, 4U},
                {{3U}, 4U}
            };
            tx.inputs = duplicate_inputs;
            assert(!zbtc_transaction_is_valid(&tx));
        }
        tx.inputs = tx_inputs;
        {
            const zbtc_tx_output invalid_outputs[1] = {
                {ZBTC_MAX_MONEY + UINT64_C(1), {script, sizeof(script)}}
            };
            tx.outputs = invalid_outputs;
            tx.output_count = 1U;
            assert(!zbtc_transaction_is_valid(&tx));
        }
    }

    {
        const uint8_t previous_id[ZBTC_TX_ID_SIZE] = {9U};
        const uint8_t new_id[ZBTC_TX_ID_SIZE] = {8U};
        const uint8_t lock_script[] = {0x51U};
        zbtc_utxo_entry storage[4];
        zbtc_utxo_set set;
        const zbtc_tx_input spend_inputs[1] = {{{9U}, 0U}};
        const zbtc_tx_output spend_outputs[1] = {
            {UINT64_C(40000000), {lock_script, sizeof(lock_script)}}
        };
        const zbtc_transaction spend = {
            1U, spend_inputs, 1U, spend_outputs, 1U, 0U
        };
        assert(zbtc_utxo_set_init(&set, storage, 4U));
        assert(zbtc_utxo_set_add(&set, previous_id, 0U, UINT64_C(50000000)));
        assert(!zbtc_utxo_set_add(&set, previous_id, 0U, UINT64_C(50000000)));
        assert(zbtc_utxo_apply_transaction(&set, &spend, new_id));
        assert(set.count == 1U);
        assert(set.entries[0].amount == UINT64_C(40000000));
        assert(!zbtc_utxo_apply_transaction(&set, &spend, new_id));
    }

    {
        const uint8_t first_id[ZBTC_TX_ID_SIZE] = {0x11U};
        const uint8_t second_id[ZBTC_TX_ID_SIZE] = {0x22U};
        const uint8_t missing_id[ZBTC_TX_ID_SIZE] = {0x33U};
        const uint8_t result_id[ZBTC_TX_ID_SIZE] = {0x44U};
        const uint8_t script[] = {0x51U};
        zbtc_utxo_entry storage[4];
        zbtc_utxo_set set;
        size_t position = 0U;
        const zbtc_tx_input valid_inputs[2] = {
            {{0x11U}, 0U},
            {{0x22U}, 1U}
        };
        const zbtc_tx_output valid_outputs[1] = {
            {UINT64_C(45000000), {script, sizeof(script)}}
        };
        const zbtc_transaction valid_spend = {
            1U, valid_inputs, 2U, valid_outputs, 1U, 0U
        };
        const zbtc_tx_input missing_inputs[2] = {
            {{0x11U}, 0U},
            {{0x33U}, 9U}
        };
        const zbtc_transaction missing_spend = {
            1U, missing_inputs, 2U, valid_outputs, 1U, 0U
        };

        assert(zbtc_utxo_set_init(&set, storage, 4U));
        assert(zbtc_utxo_set_add(&set, first_id, 0U, UINT64_C(30000000)));
        assert(zbtc_utxo_set_add(&set, second_id, 1U, UINT64_C(20000000)));

        assert(!zbtc_utxo_apply_transaction(&set, &missing_spend, result_id));
        assert(set.count == 2U);
        assert(zbtc_utxo_set_find(&set, first_id, 0U, &position));
        assert(zbtc_utxo_set_find(&set, second_id, 1U, &position));

        assert(zbtc_utxo_apply_transaction(&set, &valid_spend, result_id));
        assert(set.count == 1U);
        assert(zbtc_utxo_set_find(&set, result_id, 0U, &position));
        assert(set.entries[position].amount == UINT64_C(45000000));
        assert(!zbtc_utxo_set_find(&set, first_id, 0U, &position));
        assert(!zbtc_utxo_set_find(&set, second_id, 1U, &position));

        {
            const zbtc_tx_input overspend_inputs[1] = {{{0x44U}, 0U}};
            const zbtc_tx_output overspend_outputs[1] = {
                {UINT64_C(46000000), {script, sizeof(script)}}
            };
            const zbtc_transaction overspend = {
                1U, overspend_inputs, 1U, overspend_outputs, 1U, 0U
            };
            assert(!zbtc_utxo_apply_transaction(&set, &overspend, first_id));
            assert(set.count == 1U);
            assert(zbtc_utxo_set_find(&set, result_id, 0U, &position));
        }
        (void)missing_id;
    }
    {
        const uint8_t input_id[ZBTC_TX_ID_SIZE] = {0x61U};
        const uint8_t collision_id[ZBTC_TX_ID_SIZE] = {0x62U};
        const uint8_t new_id[ZBTC_TX_ID_SIZE] = {0x62U};
        const uint8_t script[] = {0x51U};
        zbtc_utxo_entry storage[2];
        zbtc_utxo_set set;
        size_t position = 0U;
        const zbtc_tx_input inputs[1] = {{{0x61U}, 0U}};
        const zbtc_tx_output outputs[1] = {
            {UINT64_C(30000000), {script, sizeof(script)}}
        };
        const zbtc_transaction collision_spend = {
            1U, inputs, 1U, outputs, 1U, 0U
        };

        assert(zbtc_utxo_set_init(&set, storage, 2U));
        assert(zbtc_utxo_set_add(&set, input_id, 0U, UINT64_C(40000000)));
        assert(zbtc_utxo_set_add(&set, collision_id, 0U, UINT64_C(10000000)));
        assert(!zbtc_utxo_apply_transaction(&set, &collision_spend, new_id));
        assert(set.count == 2U);
        assert(zbtc_utxo_set_find(&set, input_id, 0U, &position));
        assert(set.entries[position].amount == UINT64_C(40000000));
        assert(zbtc_utxo_set_find(&set, collision_id, 0U, &position));
        assert(set.entries[position].amount == UINT64_C(10000000));
    }

    {
        const uint8_t input_id[ZBTC_TX_ID_SIZE] = {0x71U};
        const uint8_t new_id[ZBTC_TX_ID_SIZE] = {0x72U};
        const uint8_t script[] = {0x51U};
        zbtc_utxo_entry storage[1];
        zbtc_utxo_set set;
        size_t position = 0U;
        const zbtc_tx_input inputs[1] = {{{0x71U}, 0U}};
        const zbtc_tx_output outputs[2] = {
            {UINT64_C(10000000), {script, sizeof(script)}},
            {UINT64_C(10000000), {script, sizeof(script)}}
        };
        const zbtc_transaction capacity_spend = {
            1U, inputs, 1U, outputs, 2U, 0U
        };

        assert(zbtc_utxo_set_init(&set, storage, 1U));
        assert(zbtc_utxo_set_add(&set, input_id, 0U, UINT64_C(30000000)));
        assert(!zbtc_utxo_apply_transaction(&set, &capacity_spend, new_id));
        assert(set.count == 1U);
        assert(zbtc_utxo_set_find(&set, input_id, 0U, &position));
        assert(set.entries[position].amount == UINT64_C(30000000));
    }

    return 0;
}
