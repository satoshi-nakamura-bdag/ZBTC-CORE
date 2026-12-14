#define _POSIX_C_SOURCE 200809L

#include "zbtc/p2p/tcp.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <netdb.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "zbtc/p2p/frame.h"

static int64_t zbtc_p2p_tcp_now_ms(void)
{
    struct timespec value;

    if (clock_gettime(CLOCK_MONOTONIC, &value) != 0) {
        return -1;
    }
    return ((int64_t)value.tv_sec * INT64_C(1000)) +
           ((int64_t)value.tv_nsec / INT64_C(1000000));
}

static bool zbtc_p2p_tcp_wait(
    int socket_fd,
    short events,
    int64_t deadline_ms)
{
    struct pollfd descriptor;
    int64_t now;
    int64_t remaining;
    int timeout;
    int result;

    descriptor.fd = socket_fd;
    descriptor.events = events;
    descriptor.revents = 0;

    for (;;) {
        now = zbtc_p2p_tcp_now_ms();
        if (now < 0 || now >= deadline_ms) {
            return false;
        }
        remaining = deadline_ms - now;
        timeout = remaining > (int64_t)INT_MAX
            ? INT_MAX
            : (int)remaining;
        result = poll(&descriptor, 1U, timeout);
        if (result > 0) {
            if ((descriptor.revents & events) != 0) {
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

static bool zbtc_p2p_tcp_send_all(
    int socket_fd,
    const uint8_t *data,
    size_t length,
    int64_t deadline_ms)
{
    size_t offset = 0U;

    while (offset < length) {
        ssize_t sent;

        if (!zbtc_p2p_tcp_wait(socket_fd, POLLOUT, deadline_ms)) {
            return false;
        }
#ifdef MSG_NOSIGNAL
        sent = send(socket_fd, data + offset, length - offset, MSG_NOSIGNAL);
#else
        sent = send(socket_fd, data + offset, length - offset, 0);
#endif
        if (sent > 0) {
            offset += (size_t)sent;
        } else if (sent < 0 && errno == EINTR) {
            continue;
        } else if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            continue;
        } else {
            return false;
        }
    }
    return true;
}

static bool zbtc_p2p_tcp_receive_exact(
    int socket_fd,
    uint8_t *data,
    size_t length,
    int64_t deadline_ms)
{
    size_t offset = 0U;

    while (offset < length) {
        ssize_t received;

        if (!zbtc_p2p_tcp_wait(socket_fd, POLLIN, deadline_ms)) {
            return false;
        }
        received = recv(socket_fd, data + offset, length - offset, 0);
        if (received > 0) {
            offset += (size_t)received;
        } else if (received < 0 && errno == EINTR) {
            continue;
        } else if (received < 0 &&
                   (errno == EAGAIN || errno == EWOULDBLOCK)) {
            continue;
        } else {
            return false;
        }
    }
    return true;
}

int zbtc_p2p_tcp_connect(
    const char *host,
    uint16_t port,
    uint32_t timeout_ms)
{
    struct addrinfo hints;
    struct addrinfo *addresses = NULL;
    struct addrinfo *address;
    char service[6];
    int result_fd = -1;
    int lookup_result;

    if (host == NULL || host[0] == '\0' || port == 0U || timeout_ms == 0U) {
        return -1;
    }

    (void)snprintf(service, sizeof(service), "%u", (unsigned int)port);
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    lookup_result = getaddrinfo(host, service, &hints, &addresses);
    if (lookup_result != 0) {
        return -1;
    }

    for (address = addresses; address != NULL; address = address->ai_next) {
        int socket_fd;
        int original_flags;
        int connect_result;
        int socket_error = 0;
        socklen_t error_length = (socklen_t)sizeof(socket_error);
        int64_t now = zbtc_p2p_tcp_now_ms();
        int64_t deadline;

        if (now < 0 || (uint64_t)now > (uint64_t)INT64_MAX - timeout_ms) {
            break;
        }
        deadline = now + (int64_t)timeout_ms;
        socket_fd = socket(address->ai_family, address->ai_socktype,
                           address->ai_protocol);
        if (socket_fd < 0) {
            continue;
        }
        original_flags = fcntl(socket_fd, F_GETFL, 0);
        if (original_flags < 0 ||
            fcntl(socket_fd, F_SETFL, original_flags | O_NONBLOCK) < 0) {
            (void)close(socket_fd);
            continue;
        }

        connect_result = connect(socket_fd, address->ai_addr,
                                 address->ai_addrlen);
        if (connect_result == 0 ||
            (errno == EINPROGRESS &&
             zbtc_p2p_tcp_wait(socket_fd, POLLOUT, deadline))) {
            if (getsockopt(socket_fd, SOL_SOCKET, SO_ERROR, &socket_error,
                           &error_length) == 0 && socket_error == 0 &&
                fcntl(socket_fd, F_SETFL, original_flags) == 0) {
                result_fd = socket_fd;
                break;
            }
        }
        (void)close(socket_fd);
    }

    freeaddrinfo(addresses);
    return result_fd;
}


int zbtc_p2p_tcp_listen(
    const char *bind_host,
    uint16_t port,
    int backlog)
{
    struct addrinfo hints;
    struct addrinfo *addresses = NULL;
    struct addrinfo *address;
    char service[6];
    int listener_fd = -1;

    if (backlog < 1 || backlog > 128) {
        return -1;
    }

    (void)snprintf(service, sizeof(service), "%u", (unsigned int)port);
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(bind_host, service, &hints, &addresses) != 0) {
        return -1;
    }

    for (address = addresses; address != NULL; address = address->ai_next) {
        int enabled = 1;
        int flags;
        int socket_fd = socket(
            address->ai_family, address->ai_socktype, address->ai_protocol);

        if (socket_fd < 0) {
            continue;
        }
        if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR,
                       &enabled, (socklen_t)sizeof(enabled)) != 0 ||
            bind(socket_fd, address->ai_addr, address->ai_addrlen) != 0 ||
            listen(socket_fd, backlog) != 0) {
            (void)close(socket_fd);
            continue;
        }
        flags = fcntl(socket_fd, F_GETFL, 0);
        if (flags < 0 ||
            fcntl(socket_fd, F_SETFL, flags | O_NONBLOCK) != 0 ||
            fcntl(socket_fd, F_SETFD, FD_CLOEXEC) != 0) {
            (void)close(socket_fd);
            continue;
        }
        listener_fd = socket_fd;
        break;
    }

    freeaddrinfo(addresses);
    return listener_fd;
}

int zbtc_p2p_tcp_accept(int listener_fd, uint32_t timeout_ms)
{
    int64_t now;
    int64_t deadline;

    if (listener_fd < 0 || timeout_ms == 0U) {
        return -1;
    }
    now = zbtc_p2p_tcp_now_ms();
    if (now < 0 || (uint64_t)now > (uint64_t)INT64_MAX - timeout_ms) {
        return -1;
    }
    deadline = now + (int64_t)timeout_ms;

    for (;;) {
        int accepted_fd;
        int flags;

        if (!zbtc_p2p_tcp_wait(listener_fd, POLLIN, deadline)) {
            return -1;
        }
        accepted_fd = accept(listener_fd, NULL, NULL);
        if (accepted_fd >= 0) {
            flags = fcntl(accepted_fd, F_GETFD, 0);
            if (flags < 0 ||
                fcntl(accepted_fd, F_SETFD, flags | FD_CLOEXEC) != 0) {
                (void)close(accepted_fd);
                return -1;
            }
            return accepted_fd;
        }
        if (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK) {
            return -1;
        }
    }
}

bool zbtc_p2p_tcp_send_frame(
    int socket_fd,
    uint16_t message_type,
    const uint8_t *payload,
    size_t payload_length,
    uint32_t timeout_ms)
{
    uint8_t *encoded;
    size_t encoded_capacity;
    size_t encoded_length = 0U;
    int64_t now;
    int64_t deadline;
    bool success;

    if (socket_fd < 0 || timeout_ms == 0U ||
        payload_length > ZBTC_P2P_MAX_PAYLOAD_SIZE ||
        payload_length > SIZE_MAX - ZBTC_P2P_FRAME_HEADER_SIZE) {
        return false;
    }
    now = zbtc_p2p_tcp_now_ms();
    if (now < 0 || (uint64_t)now > (uint64_t)INT64_MAX - timeout_ms) {
        return false;
    }
    deadline = now + (int64_t)timeout_ms;
    encoded_capacity = ZBTC_P2P_FRAME_HEADER_SIZE + payload_length;
    encoded = (uint8_t *)malloc(encoded_capacity);
    if (encoded == NULL) {
        return false;
    }
    success = zbtc_p2p_frame_encode(
        message_type, payload, payload_length, encoded,
        encoded_capacity, &encoded_length) &&
        zbtc_p2p_tcp_send_all(
            socket_fd, encoded, encoded_length, deadline);
    free(encoded);
    return success;
}

bool zbtc_p2p_tcp_receive_frame(
    int socket_fd,
    uint8_t *buffer,
    size_t buffer_capacity,
    size_t *frame_size,
    uint32_t timeout_ms)
{
    int64_t now;
    int64_t deadline;
    size_t required_size = 0U;
    zbtc_p2p_frame_status status;

    if (socket_fd < 0 || buffer == NULL || frame_size == NULL ||
        buffer_capacity < ZBTC_P2P_FRAME_HEADER_SIZE || timeout_ms == 0U) {
        return false;
    }
    now = zbtc_p2p_tcp_now_ms();
    if (now < 0 || (uint64_t)now > (uint64_t)INT64_MAX - timeout_ms) {
        return false;
    }
    deadline = now + (int64_t)timeout_ms;

    if (!zbtc_p2p_tcp_receive_exact(
            socket_fd, buffer, ZBTC_P2P_FRAME_HEADER_SIZE, deadline)) {
        return false;
    }
    status = zbtc_p2p_frame_inspect(
        buffer, ZBTC_P2P_FRAME_HEADER_SIZE, &required_size);
    if (status == ZBTC_P2P_FRAME_INVALID ||
        required_size > buffer_capacity) {
        return false;
    }
    if (required_size > ZBTC_P2P_FRAME_HEADER_SIZE &&
        !zbtc_p2p_tcp_receive_exact(
            socket_fd, buffer + ZBTC_P2P_FRAME_HEADER_SIZE,
            required_size - ZBTC_P2P_FRAME_HEADER_SIZE, deadline)) {
        return false;
    }
    *frame_size = required_size;
    return true;
}
