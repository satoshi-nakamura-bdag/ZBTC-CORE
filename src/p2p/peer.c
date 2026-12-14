#include "zbtc/p2p/peer.h"

static uint32_t zbtc_p2p_read_u32(const uint8_t *input)
{
    return (uint32_t)input[0] |
           ((uint32_t)input[1] << 8U) |
           ((uint32_t)input[2] << 16U) |
           ((uint32_t)input[3] << 24U);
}

static uint64_t zbtc_p2p_read_u64(const uint8_t *input)
{
    return (uint64_t)zbtc_p2p_read_u32(input) |
           ((uint64_t)zbtc_p2p_read_u32(input + 4U) << 32U);
}

static bool zbtc_p2p_is_application_message(uint16_t message_type)
{
    return message_type >= ZBTC_P2P_MSG_PING &&
           message_type <= ZBTC_P2P_MSG_REJECT;
}

bool zbtc_p2p_peer_init(
    zbtc_p2p_peer *peer,
    uint32_t protocol_version,
    uint32_t network_magic,
    uint64_t local_nonce)
{
    if (peer == NULL || protocol_version == 0U || local_nonce == 0U) {
        return false;
    }

    peer->protocol_version = protocol_version;
    peer->network_magic = network_magic;
    peer->local_nonce = local_nonce;
    peer->remote_nonce = 0U;
    peer->version_sent = false;
    peer->version_received = false;
    peer->verack_sent = false;
    peer->verack_received = false;
    peer->failed = false;
    return true;
}

bool zbtc_p2p_peer_is_established(const zbtc_p2p_peer *peer)
{
    return peer != NULL && !peer->failed &&
           peer->version_sent && peer->version_received &&
           peer->verack_sent && peer->verack_received;
}

bool zbtc_p2p_peer_mark_sent(zbtc_p2p_peer *peer, uint16_t message_type)
{
    if (peer == NULL || peer->failed) {
        return false;
    }

    if (message_type == ZBTC_P2P_MSG_VERSION) {
        if (peer->version_sent || peer->verack_sent) {
            peer->failed = true;
            return false;
        }
        peer->version_sent = true;
        return true;
    }

    if (message_type == ZBTC_P2P_MSG_VERACK) {
        if (!peer->version_sent || !peer->version_received ||
            peer->verack_sent) {
            peer->failed = true;
            return false;
        }
        peer->verack_sent = true;
        return true;
    }

    if (zbtc_p2p_is_application_message(message_type) &&
        zbtc_p2p_peer_is_established(peer)) {
        return true;
    }

    peer->failed = true;
    return false;
}

bool zbtc_p2p_peer_receive(
    zbtc_p2p_peer *peer,
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length)
{
    if (peer == NULL || peer->failed ||
        (payload_length > 0U && payload == NULL)) {
        return false;
    }

    if (message_type == ZBTC_P2P_MSG_VERSION) {
        uint32_t remote_version;
        uint32_t remote_magic;
        uint64_t remote_nonce;

        if (!peer->version_sent || peer->version_received ||
            peer->verack_sent ||
            payload_length != ZBTC_P2P_VERSION_PAYLOAD_SIZE) {
            peer->failed = true;
            return false;
        }

        remote_version = zbtc_p2p_read_u32(payload);
        remote_magic = zbtc_p2p_read_u32(payload + 4U);
        remote_nonce = zbtc_p2p_read_u64(payload + 8U);
        if (remote_version != peer->protocol_version ||
            remote_magic != peer->network_magic ||
            remote_nonce == 0U || remote_nonce == peer->local_nonce) {
            peer->failed = true;
            return false;
        }

        peer->remote_nonce = remote_nonce;
        peer->version_received = true;
        return true;
    }

    if (message_type == ZBTC_P2P_MSG_VERACK) {
        if (!peer->version_sent || !peer->version_received ||
            peer->verack_received || payload_length != 0U) {
            peer->failed = true;
            return false;
        }
        peer->verack_received = true;
        return true;
    }

    if (zbtc_p2p_is_application_message(message_type) &&
        zbtc_p2p_peer_is_established(peer)) {
        return true;
    }

    peer->failed = true;
    return false;
}
