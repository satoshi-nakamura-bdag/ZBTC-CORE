#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/p2p/frame.h"

int main(void)
{
    const uint8_t payload[] = {0x00U, 0x01U, 0x7fU, 0xffU};
    uint8_t encoded[ZBTC_P2P_FRAME_HEADER_SIZE + sizeof(payload)];
    zbtc_p2p_frame_view frame = {0};
    size_t written = 0U;
    size_t required = 0U;

    assert(zbtc_p2p_frame_encode(
        3U, payload, sizeof(payload), encoded, sizeof(encoded), &written));
    assert(written == sizeof(encoded));
    assert(zbtc_p2p_frame_inspect(encoded, 10U, &required) ==
           ZBTC_P2P_FRAME_NEED_MORE);
    assert(zbtc_p2p_frame_inspect(encoded, ZBTC_P2P_FRAME_HEADER_SIZE, &required) ==
           ZBTC_P2P_FRAME_NEED_MORE);
    assert(required == sizeof(encoded));
    assert(zbtc_p2p_frame_inspect(encoded, written, &required) ==
           ZBTC_P2P_FRAME_COMPLETE);
    assert(required == written);
    assert(zbtc_p2p_frame_inspect(NULL, 1U, &required) ==
           ZBTC_P2P_FRAME_INVALID);
    assert(zbtc_p2p_frame_decode(encoded, written, &frame));
    assert(frame.message_type == 3U);
    assert(frame.payload_length == sizeof(payload));
    assert(memcmp(frame.payload, payload, sizeof(payload)) == 0);

    encoded[ZBTC_P2P_FRAME_HEADER_SIZE] ^= 0x01U;
    assert(!zbtc_p2p_frame_decode(encoded, written, &frame));
    encoded[ZBTC_P2P_FRAME_HEADER_SIZE] ^= 0x01U;

    assert(!zbtc_p2p_frame_decode(encoded, written - 1U, &frame));
    assert(!zbtc_p2p_frame_decode(encoded, written + 1U, &frame));

    encoded[8U] = 0xffU;
    encoded[9U] = 0xffU;
    encoded[10U] = 0xffU;
    encoded[11U] = 0x7fU;
    assert(zbtc_p2p_frame_inspect(encoded, ZBTC_P2P_FRAME_HEADER_SIZE, &required) ==
           ZBTC_P2P_FRAME_INVALID);
    encoded[8U] = (uint8_t)sizeof(payload);
    encoded[9U] = 0U;
    encoded[10U] = 0U;
    encoded[11U] = 0U;

    encoded[4U] = 0x02U;
    assert(!zbtc_p2p_frame_decode(encoded, written, &frame));

    assert(!zbtc_p2p_frame_encode(
        0U, payload, sizeof(payload), encoded, sizeof(encoded), &written));
    assert(!zbtc_p2p_frame_encode(
        3U, NULL, sizeof(payload), encoded, sizeof(encoded), &written));
    assert(!zbtc_p2p_frame_encode(
        3U, payload, sizeof(payload), encoded, sizeof(payload), &written));

    assert(zbtc_p2p_frame_encode(1U, NULL, 0U, encoded, sizeof(encoded), &written));
    assert(written == ZBTC_P2P_FRAME_HEADER_SIZE);
    assert(zbtc_p2p_frame_decode(encoded, written, &frame));
    assert(frame.payload_length == 0U);

    return 0;
}
