#ifndef ZBTC_BLOCK_POW_H
#define ZBTC_BLOCK_POW_H

#include <stdbool.h>
#include <stdint.h>

#include "zbtc/block/header.h"
#include "zbtc/pow/target.h"

/*
 * Checks compact-target canonicality, the configured proof-of-work limit,
 * and the header SHA-256d hash. This is a context-free PoW check only.
 */
bool zbtc_block_header_check_pow(
    const zbtc_block_header *header,
    const uint8_t pow_limit[ZBTC_POW_TARGET_SIZE]);

#endif
