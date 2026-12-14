#include "zbtc/p2p/frame.h"

#include <string.h>

#include "zbtc/crypto/hash.h"

static void zbtc_p2p_write_u16(uint8_t *output, uint16_t value)
{
    output[0] = (uint8_t)(value & UINT16_C(0xff));
    output[1] = (uint8_t)((value >> 8U) & UINT16_C(0xff));
}

static void zbtc_p2p_write_u32(uint8_t *output, uint32_t value)
{
    output[0] = (uint8_t)(value & UINT32_C(0xff));
    output[1] = (uint8_t)((value >> 8U) & UINT32_C(0xff));
    output[2] = (uint8_t)((value >> 16U) & UINT32_C(0xff));
    output[3] = (uint8_t)((value >> 24U) & UINT32_C(0xff));
}

static uint16_t zbtc_p2p_read_u16(const uint8_t *input)
{
    return (uint16_t)((uint16_t)input[0] | ((uint16_t)input[1] << 8U));
}

static uint32_t zbtc_p2p_read_u32(const uint8_t *input)
{
    return (uint32_t)input[0] |
           ((uint32_t)input[1] << 8U) |
           ((uint32_t)input[2] << 16U) |
           ((uint32_t)input[3] << 24U);
}

zbtc_p2p_frame_status zbtc_p2p_frame_inspect(
    const uint8_t *buffer,
    size_t available,
    size_t *frame_size)
{
    uint32_t payload_length;
    size_t required_size;

    if (frame_size == NULL || (available > 0U && buffer == NULL)) {
        return ZBTC_P2P_FRAME_INVALID;
    }
    if (available < ZBTC_P2P_FRAME_HEADER_SIZE) {
        return ZBTC_P2P_FRAME_NEED_MORE;
    }
    if (memcmp(buffer, ZBTC_P2P_FRAME_MAGIC, 4U) != 0 ||
        zbtc_p2p_read_u16(buffer + 4U) != ZBTC_P2P_FRAME_VERSION ||
        zbtc_p2p_read_u16(buffer + 6U) == 0U) {
        return ZBTC_P2P_FRAME_INVALID;
    }

    payload_length = zbtc_p2p_read_u32(buffer + 8U);
    if (payload_length > ZBTC_P2P_MAX_PAYLOAD_SIZE ||
        (size_t)payload_length > SIZE_MAX - ZBTC_P2P_FRAME_HEADER_SIZE) {
        return ZBTC_P2P_FRAME_INVALID;
    }

    required_size = ZBTC_P2P_FRAME_HEADER_SIZE + (size_t)payload_length;
    *frame_size = required_size;
    return available >= required_size
        ? ZBTC_P2P_FRAME_COMPLETE
        : ZBTC_P2P_FRAME_NEED_MORE;
}

bool zbtc_p2p_frame_encode(
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length,
    uint8_t *output,
    size_t output_capacity,
    size_t *written)
{
    size_t total_size;
    uint8_t checksum[ZBTC_P2P_FRAME_CHECKSUM_SIZE];

    if (message_type == 0U || payload_length > ZBTC_P2P_MAX_PAYLOAD_SIZE ||
        (payload_length > 0U && payload == NULL) ||
        output == NULL || written == NULL ||
        payload_length > SIZE_MAX - ZBTC_P2P_FRAME_HEADER_SIZE) {
        return false;
    }

    total_size = ZBTC_P2P_FRAME_HEADER_SIZE + payload_length;
    if (output_capacity < total_size) {
        return false;
    }

    memcpy(output, ZBTC_P2P_FRAME_MAGIC, 4U);
    zbtc_p2p_write_u16(output + 4U, ZBTC_P2P_FRAME_VERSION);
    zbtc_p2p_write_u16(output + 6U, message_type);
    zbtc_p2p_write_u32(output + 8U, (uint32_t)payload_length);
    if (payload_length > 0U) {
        memcpy(output + ZBTC_P2P_FRAME_HEADER_SIZE, payload, payload_length);
    }
    if (!zbtc_sha256d(payload, payload_length, checksum)) {
        return false;
    }
    memcpy(output + 12U, checksum, sizeof(checksum));
    *written = total_size;
    return true;
}

bool zbtc_p2p_frame_decode(
    const uint8_t *encoded,
    size_t encoded_length,
    zbtc_p2p_frame_view *frame)
{
    uint32_t payload_length;
    size_t expected_size;
    uint8_t checksum[ZBTC_P2P_FRAME_CHECKSUM_SIZE];

    if (encoded == NULL || frame == NULL ||
        encoded_length < ZBTC_P2P_FRAME_HEADER_SIZE ||
        memcmp(encoded, ZBTC_P2P_FRAME_MAGIC, 4U) != 0 ||
        zbtc_p2p_read_u16(encoded + 4U) != ZBTC_P2P_FRAME_VERSION ||
        zbtc_p2p_read_u16(encoded + 6U) == 0U) {
        return false;
    }

    payload_length = zbtc_p2p_read_u32(encoded + 8U);
    if (payload_length > ZBTC_P2P_MAX_PAYLOAD_SIZE ||
        (size_t)payload_length > SIZE_MAX - ZBTC_P2P_FRAME_HEADER_SIZE) {
        return false;
    }
    expected_size = ZBTC_P2P_FRAME_HEADER_SIZE + (size_t)payload_length;
    if (encoded_length != expected_size ||
        !zbtc_sha256d(encoded + ZBTC_P2P_FRAME_HEADER_SIZE,
                      (size_t)payload_length, checksum) ||
        memcmp(checksum, encoded + 12U, sizeof(checksum)) != 0) {
        return false;
    }

    frame->message_type = zbtc_p2p_read_u16(encoded + 6U);
    frame->payload = encoded + ZBTC_P2P_FRAME_HEADER_SIZE;
    frame->payload_length = (size_t)payload_length;
    return true;
}
