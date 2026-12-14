#define _POSIX_C_SOURCE 200809L

#include "zbtc/p2p/tcp_listener.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

static int64_t zbtc_p2p_listener_now_ms(void)
{
    struct timespec value;

    if (clock_gettime(CLOCK_MONOTONIC, &value) != 0) {
        return -1;
    }
    return ((int64_t)value.tv_sec * INT64_C(1000)) +
           ((int64_t)value.tv_nsec / INT64_C(1000000));
}

static bool zbtc_p2p_listener_wait(
    int listener_fd,
    int64_t deadline_ms)
{
    struct pollfd descriptor;
    int64_t now;
    int64_t remaining;
    int timeout;
    int result;

    descriptor.fd = listener_fd;
    descriptor.events = POLLIN;
    descriptor.revents = 0;

    for (;;) {
        now = zbtc_p2p_listener_now_ms();
        if (now < 0 || now >= deadline_ms) {
            return false;
        }
        remaining = deadline_ms - now;
        timeout = remaining > (int64_t)INT_MAX
            ? INT_MAX
            : (int)remaining;
        result = poll(&descriptor, 1U, timeout);
        if (result > 0) {
            if ((descriptor.revents & POLLIN) != 0) {
                return true;
            }
            if ((descriptor.revents & (POLLERR | POLLHUP | POLLNVAL)) != 0) {
                return false;
            }
        } else if (result == 0) {
            return false;
        } else if (errno != EINTR) {
            return false;
        }
    }
}

int zbtc_p2p_tcp_listen(
    const char *bind_host,
    uint16_t port,
    int backlog,
    uint16_t *bound_port)
{
    struct addrinfo hints;
    struct addrinfo *addresses = NULL;
    struct addrinfo *address;
    struct sockaddr_storage local_address;
    socklen_t local_length = (socklen_t)sizeof(local_address);
    char service[6];
    int listener_fd = -1;
    int lookup_result;

    if (backlog <= 0) {
        return -1;
    }

    (void)snprintf(service, sizeof(service), "%u", (unsigned int)port);
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    lookup_result = getaddrinfo(bind_host, service, &hints, &addresses);
    if (lookup_result != 0) {
        return -1;
    }

    for (address = addresses; address != NULL; address = address->ai_next) {
        int socket_fd;
        int flags;

        socket_fd = socket(address->ai_family, address->ai_socktype,
                           address->ai_protocol);
        if (socket_fd < 0) {
            continue;
        }
        if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR,
                       &(int){1}, (socklen_t)sizeof(int)) != 0 ||
            bind(socket_fd, address->ai_addr, address->ai_addrlen) != 0 ||
            listen(socket_fd, backlog) != 0) {
            (void)close(socket_fd);
            continue;
        }
        flags = fcntl(socket_fd, F_GETFL, 0);
        if (flags < 0 || fcntl(socket_fd, F_SETFL, flags | O_NONBLOCK) < 0) {
            (void)close(socket_fd);
            continue;
        }
        listener_fd = socket_fd;
        break;
    }
    freeaddrinfo(addresses);

    if (listener_fd < 0) {
        return -1;
    }
    if (bound_port != NULL) {
        if (getsockname(listener_fd, (struct sockaddr *)&local_address,
                        &local_length) != 0) {
            (void)close(listener_fd);
            return -1;
        }
        if (local_address.ss_family == AF_INET) {
            const struct sockaddr_in *ipv4 =
                (const struct sockaddr_in *)&local_address;
            *bound_port = ntohs(ipv4->sin_port);
        } else if (local_address.ss_family == AF_INET6) {
            const struct sockaddr_in6 *ipv6 =
                (const struct sockaddr_in6 *)&local_address;
            *bound_port = ntohs(ipv6->sin6_port);
        } else {
            (void)close(listener_fd);
            return -1;
        }
    }
    return listener_fd;
}

int zbtc_p2p_tcp_accept(int listener_fd, uint32_t timeout_ms)
{
    int64_t now;
    int64_t deadline;

    if (listener_fd < 0 || timeout_ms == 0U) {
        return -1;
    }
    now = zbtc_p2p_listener_now_ms();
    if (now < 0 || (uint64_t)now > (uint64_t)INT64_MAX - timeout_ms) {
        return -1;
    }
    deadline = now + (int64_t)timeout_ms;

    for (;;) {
        int peer_fd;
        int flags;

        if (!zbtc_p2p_listener_wait(listener_fd, deadline)) {
            return -1;
        }
        peer_fd = accept(listener_fd, NULL, NULL);
        if (peer_fd >= 0) {
            flags = fcntl(peer_fd, F_GETFD, 0);
            if (flags < 0 ||
                fcntl(peer_fd, F_SETFD, flags | FD_CLOEXEC) < 0) {
                (void)close(peer_fd);
                return -1;
            }
            return peer_fd;
        }
        if (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK) {
            return -1;
        }
    }
}
