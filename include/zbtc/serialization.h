#ifndef ZBTC_SERIALIZATION_H
#define ZBTC_SERIALIZATION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct zbtc_writer {
    uint8_t *data;
    size_t capacity;
    size_t length;
} zbtc_writer;

typedef struct zbtc_reader {
    const uint8_t *data;
    size_t length;
    size_t offset;
} zbtc_reader;

bool zbtc_writer_init(zbtc_writer *writer, uint8_t *data, size_t capacity);
bool zbtc_writer_write_u8(zbtc_writer *writer, uint8_t value);
bool zbtc_writer_write_u32_le(zbtc_writer *writer, uint32_t value);
bool zbtc_writer_write_u64_le(zbtc_writer *writer, uint64_t value);
bool zbtc_writer_write_bytes(zbtc_writer *writer, const uint8_t *data, size_t length);

bool zbtc_reader_init(zbtc_reader *reader, const uint8_t *data, size_t length);
bool zbtc_reader_read_u8(zbtc_reader *reader, uint8_t *value);
bool zbtc_reader_read_u32_le(zbtc_reader *reader, uint32_t *value);
bool zbtc_reader_read_u64_le(zbtc_reader *reader, uint64_t *value);
bool zbtc_reader_read_bytes(zbtc_reader *reader, uint8_t *output, size_t length);

#endif
