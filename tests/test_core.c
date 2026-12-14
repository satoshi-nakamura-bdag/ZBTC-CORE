#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "zbtc/bytes.h"
#include "zbtc/serialization.h"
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
    return 0;
}
