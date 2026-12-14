#ifndef ZBTC_BYTES_H
#define ZBTC_BYTES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct zbtc_bytes_view {
    const uint8_t *data;
    size_t length;
} zbtc_bytes_view;

bool zbtc_bytes_view_is_valid(zbtc_bytes_view view);

#endif
