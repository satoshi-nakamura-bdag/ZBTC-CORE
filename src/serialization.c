#include "zbtc/serialization.h"

#include <string.h>

bool zbtc_writer_init(zbtc_writer *writer, uint8_t *data, size_t capacity)
{
    if (writer == NULL || (capacity > 0U && data == NULL)) {
        return false;
    }
    writer->data = data;
    writer->capacity = capacity;
    writer->length = 0U;
    return true;
}

bool zbtc_writer_write_bytes(zbtc_writer *writer, const uint8_t *data, size_t length)
{
    if (writer == NULL || (length > 0U && data == NULL) ||
        writer->length > writer->capacity ||
        length > writer->capacity - writer->length) {
        return false;
    }
    if (length > 0U) {
        memcpy(writer->data + writer->length, data, length);
    }
    writer->length += length;
    return true;
}

bool zbtc_writer_write_u8(zbtc_writer *writer, uint8_t value)
{
    return zbtc_writer_write_bytes(writer, &value, sizeof(value));
}

bool zbtc_writer_write_u32_le(zbtc_writer *writer, uint32_t value)
{
    const uint8_t encoded[4] = {
        (uint8_t)(value & UINT32_C(0xff)),
        (uint8_t)((value >> 8U) & UINT32_C(0xff)),
        (uint8_t)((value >> 16U) & UINT32_C(0xff)),
        (uint8_t)((value >> 24U) & UINT32_C(0xff))
    };
    return zbtc_writer_write_bytes(writer, encoded, sizeof(encoded));
}

bool zbtc_writer_write_u64_le(zbtc_writer *writer, uint64_t value)
{
    const uint8_t encoded[8] = {
        (uint8_t)(value & UINT64_C(0xff)),
        (uint8_t)((value >> 8U) & UINT64_C(0xff)),
        (uint8_t)((value >> 16U) & UINT64_C(0xff)),
        (uint8_t)((value >> 24U) & UINT64_C(0xff)),
        (uint8_t)((value >> 32U) & UINT64_C(0xff)),
        (uint8_t)((value >> 40U) & UINT64_C(0xff)),
        (uint8_t)((value >> 48U) & UINT64_C(0xff)),
        (uint8_t)((value >> 56U) & UINT64_C(0xff))
    };
    return zbtc_writer_write_bytes(writer, encoded, sizeof(encoded));
}

bool zbtc_reader_init(zbtc_reader *reader, const uint8_t *data, size_t length)
{
    if (reader == NULL || (length > 0U && data == NULL)) {
        return false;
    }
    reader->data = data;
    reader->length = length;
    reader->offset = 0U;
    return true;
}

bool zbtc_reader_read_bytes(zbtc_reader *reader, uint8_t *output, size_t length)
{
    if (reader == NULL || (length > 0U && output == NULL) ||
        reader->offset > reader->length ||
        length > reader->length - reader->offset) {
        return false;
    }
    if (length > 0U) {
        memcpy(output, reader->data + reader->offset, length);
    }
    reader->offset += length;
    return true;
}

bool zbtc_reader_read_u8(zbtc_reader *reader, uint8_t *value)
{
    return zbtc_reader_read_bytes(reader, value, sizeof(*value));
}

bool zbtc_reader_read_u32_le(zbtc_reader *reader, uint32_t *value)
{
    uint8_t encoded[4];
    if (value == NULL || !zbtc_reader_read_bytes(reader, encoded, sizeof(encoded))) {
        return false;
    }
    *value = (uint32_t)encoded[0] |
             ((uint32_t)encoded[1] << 8U) |
             ((uint32_t)encoded[2] << 16U) |
             ((uint32_t)encoded[3] << 24U);
    return true;
}

bool zbtc_reader_read_u64_le(zbtc_reader *reader, uint64_t *value)
{
    uint8_t encoded[8];
    if (value == NULL || !zbtc_reader_read_bytes(reader, encoded, sizeof(encoded))) {
        return false;
    }
    *value = (uint64_t)encoded[0] |
             ((uint64_t)encoded[1] << 8U) |
             ((uint64_t)encoded[2] << 16U) |
             ((uint64_t)encoded[3] << 24U) |
             ((uint64_t)encoded[4] << 32U) |
             ((uint64_t)encoded[5] << 40U) |
             ((uint64_t)encoded[6] << 48U) |
             ((uint64_t)encoded[7] << 56U);
    return true;
}
