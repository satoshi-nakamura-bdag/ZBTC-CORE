#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include "zbtc/p2p/frame.h"
#include "zbtc/p2p/peer.h"
#include "zbtc/p2p/tcp.h"

int main(void)
{
    int sockets[2];
    int listener;
    int client;
    int accepted;
    struct sockaddr_in local_address;
    socklen_t local_address_size = (socklen_t)sizeof(local_address);
    const uint8_t payload[] = {0x5aU, 0x42U, 0x54U, 0x43U};
    uint8_t received[ZBTC_P2P_FRAME_HEADER_SIZE + sizeof(payload)];
    zbtc_p2p_frame_view view;
    size_t received_size = 0U;

    assert(socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) == 0);
    assert(zbtc_p2p_tcp_send_frame(
        sockets[0], ZBTC_P2P_MSG_VERSION, payload, sizeof(payload), 1000U));
    assert(zbtc_p2p_tcp_receive_frame(
        sockets[1], received, sizeof(received), &received_size, 1000U));
    assert(received_size == sizeof(received));
    assert(zbtc_p2p_frame_decode(received, received_size, &view));
    assert(view.message_type == ZBTC_P2P_MSG_VERSION);
    assert(view.payload_length == sizeof(payload));
    assert(memcmp(view.payload, payload, sizeof(payload)) == 0);

    assert(!zbtc_p2p_tcp_send_frame(-1, 1U, payload, sizeof(payload), 100U));
    assert(!zbtc_p2p_tcp_receive_frame(
        -1, received, sizeof(received), &received_size, 100U));

    listener = zbtc_p2p_tcp_listen("127.0.0.1", 0U, 8);
    assert(listener >= 0);
    assert(getsockname(listener, (struct sockaddr *)&local_address,
                       &local_address_size) == 0);
    client = zbtc_p2p_tcp_connect("127.0.0.1", ntohs(local_address.sin_port),
                                  1000U);
    assert(client >= 0);
    accepted = zbtc_p2p_tcp_accept(listener, 1000U);
    assert(accepted >= 0);
    assert(zbtc_p2p_tcp_accept(listener, 10U) == -1);
    assert(zbtc_p2p_tcp_listen("127.0.0.1", 0U, 0) == -1);
    (void)close(accepted);
    (void)close(client);
    (void)close(listener);

    (void)close(sockets[0]);
    (void)close(sockets[1]);
    return 0;
}
