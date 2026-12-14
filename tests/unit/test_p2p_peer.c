#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/p2p/peer.h"

static void write_u32(uint8_t *output, uint32_t value)
{
    output[0] = (uint8_t)(value & UINT32_C(0xff));
    output[1] = (uint8_t)((value >> 8U) & UINT32_C(0xff));
    output[2] = (uint8_t)((value >> 16U) & UINT32_C(0xff));
    output[3] = (uint8_t)((value >> 24U) & UINT32_C(0xff));
}

static void write_u64(uint8_t *output, uint64_t value)
{
    write_u32(output, (uint32_t)(value & UINT64_C(0xffffffff)));
    write_u32(output + 4U, (uint32_t)(value >> 32U));
}

static void make_version(
    uint8_t payload[ZBTC_P2P_VERSION_PAYLOAD_SIZE],
    uint32_t version,
    uint32_t magic,
    uint64_t nonce)
{
    write_u32(payload, version);
    write_u32(payload + 4U, magic);
    write_u64(payload + 8U, nonce);
}

int main(void)
{
    const uint32_t version = 1U;
    const uint32_t magic = UINT32_C(0x5a425443);
    uint8_t payload[ZBTC_P2P_VERSION_PAYLOAD_SIZE];
    zbtc_p2p_peer peer;

    assert(zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(11)));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERSION));
    assert(!zbtc_p2p_peer_is_established(&peer));

    make_version(payload, version, magic, UINT64_C(22));
    assert(zbtc_p2p_peer_receive(
        &peer, ZBTC_P2P_MSG_VERSION, payload, sizeof(payload)));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERACK));
    assert(zbtc_p2p_peer_receive(&peer, ZBTC_P2P_MSG_VERACK, NULL, 0U));
    assert(zbtc_p2p_peer_is_established(&peer));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_PING));
    assert(zbtc_p2p_peer_receive(&peer, ZBTC_P2P_MSG_PONG, NULL, 0U));

    assert(zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(11)));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERSION));
    assert(!zbtc_p2p_peer_receive(&peer, ZBTC_P2P_MSG_TX, NULL, 0U));
    assert(peer.failed);

    assert(zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(11)));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERSION));
    make_version(payload, version, magic ^ UINT32_C(1), UINT64_C(22));
    assert(!zbtc_p2p_peer_receive(
        &peer, ZBTC_P2P_MSG_VERSION, payload, sizeof(payload)));
    assert(peer.failed);

    assert(zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(11)));
    assert(zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERSION));
    make_version(payload, version, magic, UINT64_C(11));
    assert(!zbtc_p2p_peer_receive(
        &peer, ZBTC_P2P_MSG_VERSION, payload, sizeof(payload)));
    assert(peer.failed);

    assert(zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(11)));
    assert(!zbtc_p2p_peer_mark_sent(&peer, ZBTC_P2P_MSG_VERACK));
    assert(peer.failed);

    assert(!zbtc_p2p_peer_init(&peer, version, magic, UINT64_C(0)));
    assert(!zbtc_p2p_peer_init(NULL, version, magic, UINT64_C(1)));
    return 0;
}
