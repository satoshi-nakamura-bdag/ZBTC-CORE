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

/* Validates one complete frame and returns a zero-copy payload view. */
bool zbtc_p2p_frame_decode(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_p2p_frame_view *frame);

#endif
