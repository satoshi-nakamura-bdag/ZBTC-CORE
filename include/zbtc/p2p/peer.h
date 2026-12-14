#ifndef ZBTC_P2P_PEER_H
#define ZBTC_P2P_PEER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_P2P_MSG_VERSION 1U
#define ZBTC_P2P_MSG_VERACK 2U
#define ZBTC_P2P_MSG_PING 3U
#define ZBTC_P2P_MSG_PONG 4U
#define ZBTC_P2P_MSG_GETHEADERS 5U
#define ZBTC_P2P_MSG_HEADERS 6U
#define ZBTC_P2P_MSG_GETDATA 7U
#define ZBTC_P2P_MSG_BLOCK 8U
#define ZBTC_P2P_MSG_TX 9U
#define ZBTC_P2P_MSG_REJECT 10U
#define ZBTC_P2P_VERSION_PAYLOAD_SIZE 16U

typedef struct zbtc_p2p_peer {
    uint32_t protocol_version;
    uint32_t network_magic;
    uint64_t local_nonce;
    uint64_t remote_nonce;
    bool version_sent;
    bool version_received;
    bool verack_sent;
    bool verack_received;
    bool failed;
} zbtc_p2p_peer;

/*
 * Initializes a peer handshake context. Nonces must be nonzero and unique
 * per connection. The version payload is 16 bytes: protocol version (LE32),
 * network magic (LE32), and connection nonce (LE64).
 */
bool zbtc_p2p_peer_init(
    zbtc_p2p_peer *peer,
    uint32_t protocol_version,
    uint32_t network_magic,
    uint64_t local_nonce);

/* Records a locally transmitted message and enforces handshake ordering. */
bool zbtc_p2p_peer_mark_sent(zbtc_p2p_peer *peer, uint16_t message_type);

/*
 * Validates a received message against the handshake state. Application
 * messages are accepted only after VERSION and VERACK have completed.
 */
bool zbtc_p2p_peer_receive(
    zbtc_p2p_peer *peer,
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length);

bool zbtc_p2p_peer_is_established(const zbtc_p2p_peer *peer);

#endif
