#ifndef ZBTC_BASE_CHECKED_H
#define ZBTC_BASE_CHECKED_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool zbtc_u64_add(uint64_t left, uint64_t right, uint64_t *result);
bool zbtc_u64_sub(uint64_t left, uint64_t right, uint64_t *result);
bool zbtc_u64_mul(uint64_t left, uint64_t right, uint64_t *result);
bool zbtc_size_add(size_t left, size_t right, size_t *result);
bool zbtc_size_mul(size_t left, size_t right, size_t *result);

#endif
