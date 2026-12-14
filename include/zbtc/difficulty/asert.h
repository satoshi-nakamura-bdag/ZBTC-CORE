#ifndef ZBTC_DIFFICULTY_ASERT_H
#define ZBTC_DIFFICULTY_ASERT_H

#include <stdbool.h>
#include <stdint.h>

#include "zbtc/pow/target.h"

/*
 * Calculates the next 256-bit ASERT target.
 * time_delta is evaluation_time - anchor_parent_time in signed seconds.
 * The caller supplies network-specific target spacing and half-life.
 * This is a draft primitive; consensus parameters and anchor rules are open.
 */
bool zbtc_asert_calculate_target(
    const uint8_t anchor_target[ZBTC_POW_TARGET_SIZE],
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE],
    int64_t time_delta,
    uint64_t height_delta,
    uint32_t target_spacing_seconds,
    uint32_t half_life_seconds,
    uint8_t next_target[ZBTC_POW_TARGET_SIZE]);

#endif
