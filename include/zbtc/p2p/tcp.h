#ifndef ZBTC_P2P_TCP_H
#define ZBTC_P2P_TCP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Opens an outbound TCP connection. The timeout applies to each TCP connect
 * attempt after name resolution. Returns a connected descriptor or -1.
 */
int zbtc_p2p_tcp_connect(
    const char *host,
    uint16_t port,
    uint32_t timeout_ms);

/*
 * Binds and listens for inbound TCP peers. A null bind_host listens on all
 * local interfaces. Port zero requests an OS-assigned ephemeral port.
 * Backlog is limited to 1..128. Returns a listening descriptor or -1.
 */
int zbtc_p2p_tcp_listen(
    const char *bind_host,
    uint16_t port,
    int backlog);

/* Accepts one inbound connection before timeout_ms expires. */
int zbtc_p2p_tcp_accept(int listener_fd, uint32_t timeout_ms);

/* Sends exactly one encoded ZBTC frame before the timeout expires. */
bool zbtc_p2p_tcp_send_frame(
    int socket_fd,
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length,
    uint32_t timeout_ms);

/*
 * Receives exactly one frame into caller-owned storage. On any failure,
 * including a timeout after partial input, the caller must close the socket
 * because the stream position may no longer be frame-aligned.
 */
bool zbtc_p2p_tcp_receive_frame(
    int socket_fd,
    uint8_t *buffer,
    size_t buffer_capacity,
    size_t *frame_size,
    uint32_t timeout_ms);

#endif
