#include <assert.h>
#include <stdint.h>
#include <unistd.h>

#include "zbtc/p2p/tcp.h"
#include "zbtc/p2p/tcp_listener.h"

int main(void)
{
    uint16_t port = 0U;
    int listener_fd = zbtc_p2p_tcp_listen("127.0.0.1", 0U, 8, &port);
    int client_fd;
    int peer_fd;

    assert(listener_fd >= 0);
    assert(port != 0U);
    assert(zbtc_p2p_tcp_accept(listener_fd, 1U) == -1);

    client_fd = zbtc_p2p_tcp_connect("127.0.0.1", port, 1000U);
    assert(client_fd >= 0);
    peer_fd = zbtc_p2p_tcp_accept(listener_fd, 1000U);
    assert(peer_fd >= 0);

    (void)close(peer_fd);
    (void)close(client_fd);
    (void)close(listener_fd);

    assert(zbtc_p2p_tcp_listen("127.0.0.1", 0U, 0, NULL) == -1);
    assert(zbtc_p2p_tcp_accept(-1, 100U) == -1);
    return 0;
}
