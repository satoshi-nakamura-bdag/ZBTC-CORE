#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/bytes.h"
#include "zbtc/serialization.h"
#include "zbtc/transaction.h"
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
        size_t tx_written = 0U;
        (void)txid_a;
        (void)txid_b;
        assert(zbtc_transaction_is_valid(&tx));
        assert(zbtc_transaction_serialize(
            &tx, tx_encoded, sizeof(tx_encoded), &tx_written));
        assert(tx_written > 0U);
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
    return 0;
}
