#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "zbtc/p2p/frame.h"
#include "zbtc/p2p/peer.h"
#include "zbtc/p2p/tcp.h"

int main(void)
{
    int sockets[2];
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

    (void)close(sockets[0]);
    (void)close(sockets[1]);
    return 0;
}
