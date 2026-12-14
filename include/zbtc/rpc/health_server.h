#ifndef ZBTC_RPC_HEALTH_SERVER_H
#define ZBTC_RPC_HEALTH_SERVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_HEALTH_MAX_REQUEST_SIZE 4096U
#define ZBTC_HEALTH_MAX_RESPONSE_SIZE 1024U

/*
 * Builds a bounded HTTP response for GET /health.
 * Requests with an Origin header are accepted only when it exactly matches
 * allowed_origin. A NULL allowed_origin permits non-browser requests only.
 */
bool zbtc_health_build_response(
    const uint8_t *request,
    size_t request_length,
    const char *allowed_origin,
    char *response,
    size_t response_capacity,
    size_t *response_length);

/*
 * Runs a blocking, read-only HTTP health server. Bind to loopback by default.
 * Remote deployments should terminate TLS in a reverse proxy and pass the
 * exact approved browser origin.
 */
bool zbtc_health_server_run(
    const char *bind_address,
    const char *port,
    const char *allowed_origin);

#endif
