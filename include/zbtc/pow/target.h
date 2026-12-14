#ifndef ZBTC_POW_TARGET_H
#define ZBTC_POW_TARGET_H

#include <stdbool.h>
#include <stdint.h>

#define ZBTC_POW_TARGET_SIZE 32U

/* Targets are represented as 32-byte big-endian unsigned integers. */
bool zbtc_compact_target_decode(
    uint32_t compact,
    uint8_t target[ZBTC_POW_TARGET_SIZE]);

bool zbtc_compact_target_encode(
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    uint32_t *compact);

bool zbtc_target_is_within_limit(
    const uint8_t target[ZBTC_POW_TARGET_SIZE],
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE]);

/* SHA-256 digest bytes are interpreted in Bitcoin-style little-endian integer order. */
bool zbtc_pow_hash_meets_target(
    const uint8_t hash[ZBTC_POW_TARGET_SIZE],
    const uint8_t target[ZBTC_POW_TARGET_SIZE]);

#endif
