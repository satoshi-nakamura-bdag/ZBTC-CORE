#ifndef ZBTC_P2P_FRAME_H
#define ZBTC_P2P_FRAME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_P2P_FRAME_VERSION 1U
#define ZBTC_P2P_FRAME_HEADER_SIZE 44U
#define ZBTC_P2P_FRAME_CHECKSUM_SIZE 32U
#define ZBTC_P2P_MAX_PAYLOAD_SIZE 2097152U
#define ZBTC_P2P_FRAME_MAGIC "ZBTP"

typedef enum zbtc_p2p_frame_status {
    ZBTC_P2P_FRAME_INVALID = -1,
    ZBTC_P2P_FRAME_NEED_MORE = 0,
    ZBTC_P2P_FRAME_COMPLETE = 1
} zbtc_p2p_frame_status;

typedef struct zbtc_p2p_frame_view {
    uint16_t message_type;
    const uint8_t *payload;
    size_t payload_length;
} zbtc_p2p_frame_view;

/*
 * Encodes one bounded transport frame. This framing draft is not a finalized
 * network consensus or peer-discovery specification.
 */
bool zbtc_p2p_frame_encode(
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length,
    uint8_t *output,
    size_t output_capacity,
    size_t *written);

/*
 * Inspects a partial stream buffer without allocation. Once the fixed header
 * is available, validates its fields and reports the bounded total frame size.
 * COMPLETE means at least one whole frame is buffered; extra bytes may follow.
 */
zbtc_p2p_frame_status zbtc_p2p_frame_inspect(
    const uint8_t *buffer,
    size_t available,
    size_t *frame_size);

/* Validates one complete frame and returns a zero-copy payload view. */
bool zbtc_p2p_frame_decode(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_p2p_frame_view *frame);

#endif
