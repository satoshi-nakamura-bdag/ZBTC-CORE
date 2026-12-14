#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/ledger/snapshot.h"

int main(void)
{
    zbtc_utxo_entry source_entries[3] = {0};
    zbtc_utxo_entry scratch[3] = {0};
    zbtc_utxo_entry restored_entries[3] = {0};
    zbtc_utxo_set source;
    zbtc_utxo_set restored = {0};
    uint8_t encoded[ZBTC_UTXO_SNAPSHOT_HEADER_SIZE +
                    3U * ZBTC_UTXO_SNAPSHOT_ENTRY_SIZE +
                    ZBTC_UTXO_SNAPSHOT_CHECKSUM_SIZE];
    size_t written = 0U;

    source_entries[0].transaction_id[0] = 0x02U;
    source_entries[0].output_index = 1U;
    source_entries[0].amount = 200U;
    source_entries[1].transaction_id[0] = 0x01U;
    source_entries[1].output_index = 3U;
    source_entries[1].amount = 300U;
    source_entries[2].transaction_id[0] = 0x01U;
    source_entries[2].output_index = 2U;
    source_entries[2].amount = 400U;

    assert(zbtc_utxo_set_init(&source, source_entries, 3U));
    source.count = 3U;

    assert(zbtc_utxo_snapshot_encode(
        &source, scratch, 3U, encoded, sizeof(encoded), &written));
    assert(written == sizeof(encoded));
    assert(zbtc_utxo_snapshot_decode(
        encoded, written, restored_entries, 3U, &restored));
    assert(restored.count == 3U);
    assert(restored.entries[0].transaction_id[0] == 0x01U);
    assert(restored.entries[0].output_index == 2U);
    assert(restored.entries[1].output_index == 3U);
    assert(restored.entries[2].transaction_id[0] == 0x02U);
    assert(restored.entries[2].amount == 200U);

    encoded[ZBTC_UTXO_SNAPSHOT_HEADER_SIZE] ^= 0x01U;
    assert(!zbtc_utxo_snapshot_decode(
        encoded, written, restored_entries, 3U, &restored));

    assert(!zbtc_utxo_snapshot_decode(
        encoded, written - 1U, restored_entries, 3U, &restored));
    assert(!zbtc_utxo_snapshot_decode(
        encoded, written, restored_entries, 2U, &restored));

    encoded[ZBTC_UTXO_SNAPSHOT_HEADER_SIZE] ^= 0x01U;
    assert(zbtc_utxo_snapshot_encode(
        &source, scratch, 3U, encoded, sizeof(encoded), &written));
    encoded[8U] = 0x02U;
    assert(!zbtc_utxo_snapshot_decode(
        encoded, written, restored_entries, 3U, &restored));

    return 0;
}
