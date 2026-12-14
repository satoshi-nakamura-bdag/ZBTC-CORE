#define _POSIX_C_SOURCE 200809L

#include "zbtc/rpc/health_server.h"

#include <errno.h>
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

static bool zbtc_health_has_header_end(const uint8_t *request, size_t length)
{
    size_t index;

    if (length < 4U) {
        return false;
    }
    for (index = 0U; index <= length - 4U; ++index) {
        if (memcmp(request + index, "\r\n\r\n", 4U) == 0) {
            return true;
        }
    }
    return false;
}

static bool zbtc_health_origin_matches(
    const uint8_t *request,
    size_t request_length,
    const char *allowed_origin,
    bool *origin_present)
{
    size_t line_start = 0U;
    const size_t origin_name_length = sizeof("Origin:") - 1U;

    *origin_present = false;
    while (line_start < request_length) {
        size_t line_end = line_start;
        size_t value_start;
        size_t value_length;

        while (line_end + 1U < request_length &&
               !(request[line_end] == (uint8_t)'\r' &&
                 request[line_end + 1U] == (uint8_t)'\n')) {
            ++line_end;
        }
        if (line_end + 1U >= request_length || line_end == line_start) {
            break;
        }

        if (line_end - line_start >= origin_name_length &&
            strncasecmp((const char *)request + line_start,
                        "Origin:", origin_name_length) == 0) {
            *origin_present = true;
            value_start = line_start + origin_name_length;
            while (value_start < line_end &&
                   (request[value_start] == (uint8_t)' ' ||
                    request[value_start] == (uint8_t)'\t')) {
                ++value_start;
            }
            value_length = line_end - value_start;
            return allowed_origin != NULL &&
                   strlen(allowed_origin) == value_length &&
                   memcmp(request + value_start,
                          allowed_origin, value_length) == 0;
        }

        line_start = line_end + 2U;
    }
    return true;
}

bool zbtc_health_build_response(
    const uint8_t *request,
    size_t request_length,
    const char *allowed_origin,
    char *response,
    size_t response_capacity,
    size_t *response_length)
{
    static const char ok_body[] =
        "{\"service\":\"zbtc-node\",\"network\":\"testnet\","
        "\"status\":\"ok\",\"chain_ready\":false,\"height\":0}";
    static const char error_body[] = "{\"error\":\"origin_not_allowed\"}";
    static const char not_found_body[] = "{\"error\":\"not_found\"}";
    const char *body = ok_body;
    const char *status = "200 OK";
    const char *cors_header = "";
    bool origin_present;
    bool origin_matches;
    int written;

    if (request == NULL || response == NULL || response_length == NULL ||
        request_length == 0U ||
        request_length > ZBTC_HEALTH_MAX_REQUEST_SIZE ||
        response_capacity == 0U ||
        memchr(request, 0, request_length) != NULL ||
        !zbtc_health_has_header_end(request, request_length)) {
        return false;
    }

    origin_matches = zbtc_health_origin_matches(
        request, request_length, allowed_origin, &origin_present);

    if (request_length >= sizeof("GET /health HTTP/1.1\r\n") - 1U &&
        memcmp(request, "GET /health HTTP/1.1\r\n",
               sizeof("GET /health HTTP/1.1\r\n") - 1U) == 0) {
        if (origin_present && !origin_matches) {
            status = "403 Forbidden";
            body = error_body;
        } else if (origin_present && allowed_origin != NULL) {
            cors_header = "Access-Control-Allow-Origin: ";
        }
    } else {
        status = "404 Not Found";
        body = not_found_body;
    }

    if (strcmp(status, "200 OK") == 0 && origin_present &&
        allowed_origin != NULL) {
        written = snprintf(response, response_capacity,
            "HTTP/1.1 %s\r\n"
            "Content-Type: application/json\r\n"
            "Cache-Control: no-store\r\n"
            "Access-Control-Allow-Origin: %s\r\n"
            "Vary: Origin\r\n"
            "Connection: close\r\n"
            "Content-Length: %zu\r\n\r\n%s",
            status, allowed_origin, strlen(body), body);
    } else {
        (void)cors_header;
        written = snprintf(response, response_capacity,
            "HTTP/1.1 %s\r\n"
            "Content-Type: application/json\r\n"
            "Cache-Control: no-store\r\n"
            "Connection: close\r\n"
            "Content-Length: %zu\r\n\r\n%s",
            status, strlen(body), body);
    }

    if (written < 0 || (size_t)written >= response_capacity) {
        return false;
    }
    *response_length = (size_t)written;
    return true;
}

static bool zbtc_health_send_all(int socket_fd,
                                 const char *data,
                                 size_t length)
{
    size_t sent = 0U;

    while (sent < length) {
        ssize_t result = send(socket_fd, data + sent, length - sent, 0);
        if (result < 0) {
            if (errno == EINTR) {
                continue;
            }
            return false;
        }
        if (result == 0) {
            return false;
        }
        sent += (size_t)result;
    }
    return true;
}

static void zbtc_health_handle_client(
    int client_fd,
    const char *allowed_origin)
{
    uint8_t request[ZBTC_HEALTH_MAX_REQUEST_SIZE];
    char response[ZBTC_HEALTH_MAX_RESPONSE_SIZE];
    size_t request_length = 0U;
    size_t response_length = 0U;
    struct timeval timeout;
    bool complete = false;

    timeout.tv_sec = 3;
    timeout.tv_usec = 0;
    (void)setsockopt(client_fd, SOL_SOCKET, SO_RCVTIMEO,
                     &timeout, (socklen_t)sizeof(timeout));

    while (request_length < sizeof(request)) {
        ssize_t received = recv(client_fd, request + request_length,
                                sizeof(request) - request_length, 0);
        if (received < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }
        if (received == 0) {
            break;
        }
        request_length += (size_t)received;
        if (zbtc_health_has_header_end(request, request_length)) {
            complete = true;
            break;
        }
    }

    if (complete &&
        zbtc_health_build_response(request, request_length, allowed_origin,
                                   response, sizeof(response),
                                   &response_length)) {
        (void)zbtc_health_send_all(client_fd, response, response_length);
    } else {
        static const char bad_request[] =
            "HTTP/1.1 400 Bad Request\r\n"
            "Content-Length: 0\r\n"
            "Connection: close\r\n\r\n";
        (void)zbtc_health_send_all(client_fd, bad_request,
                                   sizeof(bad_request) - 1U);
    }
}

bool zbtc_health_server_run(
    const char *bind_address,
    const char *port,
    const char *allowed_origin)
{
    struct addrinfo hints;
    struct addrinfo *addresses = NULL;
    struct addrinfo *address;
    int listener = -1;
    int result;
    int reuse_address = 1;

    if (bind_address == NULL || port == NULL || port[0] == '\0' ||
        (allowed_origin != NULL &&
         (strchr(allowed_origin, '\r') != NULL ||
          strchr(allowed_origin, '\n') != NULL))) {
        return false;
    }

    (void)signal(SIGPIPE, SIG_IGN);
    (void)memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    result = getaddrinfo(bind_address, port, &hints, &addresses);
    if (result != 0) {
        (void)fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(result));
        return false;
    }

    for (address = addresses; address != NULL; address = address->ai_next) {
        listener = socket(address->ai_family, address->ai_socktype,
                          address->ai_protocol);
        if (listener < 0) {
            continue;
        }
        (void)setsockopt(listener, SOL_SOCKET, SO_REUSEADDR,
                         &reuse_address, (socklen_t)sizeof(reuse_address));
        if (bind(listener, address->ai_addr, address->ai_addrlen) == 0 &&
            listen(listener, 16) == 0) {
            break;
        }
        (void)close(listener);
        listener = -1;
    }
    freeaddrinfo(addresses);

    if (listener < 0) {
        (void)fprintf(stderr, "Unable to bind health server socket\n");
        return false;
    }

    (void)printf("ZBTC read-only health endpoint listening on %s:%s/health\n",
                 bind_address, port);
    for (;;) {
        int client_fd = accept(listener, NULL, NULL);
        if (client_fd < 0) {
            if (errno == EINTR) {
                continue;
            }
            (void)fprintf(stderr, "accept failed: %s\n", strerror(errno));
            (void)close(listener);
            return false;
        }
        zbtc_health_handle_client(client_fd, allowed_origin);
        (void)close(client_fd);
    }
}
