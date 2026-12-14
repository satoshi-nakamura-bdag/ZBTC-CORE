#ifndef ZBTC_P2P_TCP_LISTENER_H
#define ZBTC_P2P_TCP_LISTENER_H

#include <stdint.h>

/*
 * Creates a nonblocking TCP listening socket.
 * A NULL bind_host listens on all local interfaces. Port zero requests an
 * ephemeral port; bound_port receives the selected port when non-NULL.
 * Returns a listening descriptor or -1.
 */
int zbtc_p2p_tcp_listen(
    const char *bind_host,
    uint16_t port,
    int backlog,
    uint16_t *bound_port);

/*
 * Accepts one inbound connection before timeout_ms expires.
 * The listener remains open and nonblocking. The returned peer socket is
 * blocking and must be closed by the caller.
 */
int zbtc_p2p_tcp_accept(int listener_fd, uint32_t timeout_ms);

#endif
