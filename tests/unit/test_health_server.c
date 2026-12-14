#include "zbtc/rpc/health_server.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_health_response(void)
{
    static const char request[] =
        "GET /health HTTP/1.1\r\n"
        "Host: localhost\r\n"
        "Origin: https://satoshi-nakamura-bdag.github.io\r\n"
        "\r\n";
    char response[ZBTC_HEALTH_MAX_RESPONSE_SIZE];
    size_t response_length = 0U;

    assert(zbtc_health_build_response(
        (const uint8_t *)request, sizeof(request) - 1U,
        "https://satoshi-nakamura-bdag.github.io",
        response, sizeof(response), &response_length));
    assert(response_length > 0U);
    assert(strstr(response, "200 OK") != NULL);
    assert(strstr(response, "Access-Control-Allow-Origin: "
                  "https://satoshi-nakamura-bdag.github.io") != NULL);
    assert(strstr(response, "\"chain_ready\":false") != NULL);
    assert(strstr(response, "\"height\":0") != NULL);
}

static void test_reject_unapproved_origin(void)
{
    static const char request[] =
        "GET /health HTTP/1.1\r\n"
        "Origin: https://attacker.example\r\n\r\n";
    char response[ZBTC_HEALTH_MAX_RESPONSE_SIZE];
    size_t response_length = 0U;

    assert(zbtc_health_build_response(
        (const uint8_t *)request, sizeof(request) - 1U,
        "https://wallet.example",
        response, sizeof(response), &response_length));
    assert(strstr(response, "403 Forbidden") != NULL);
    assert(strstr(response, "Access-Control-Allow-Origin") == NULL);
}

static void test_reject_unterminated_and_oversized_requests(void)
{
    static const char incomplete[] = "GET /health HTTP/1.1\r\n";
    uint8_t oversized[ZBTC_HEALTH_MAX_REQUEST_SIZE + 1U];
    char response[ZBTC_HEALTH_MAX_RESPONSE_SIZE];
    size_t response_length = 0U;

    memset(oversized, (int)'A', sizeof(oversized));
    assert(!zbtc_health_build_response(
        (const uint8_t *)incomplete, sizeof(incomplete) - 1U,
        NULL, response, sizeof(response), &response_length));
    assert(!zbtc_health_build_response(
        oversized, sizeof(oversized), NULL,
        response, sizeof(response), &response_length));
}

static void test_unknown_route(void)
{
    static const char request[] =
        "GET /admin HTTP/1.1\r\nHost: localhost\r\n\r\n";
    char response[ZBTC_HEALTH_MAX_RESPONSE_SIZE];
    size_t response_length = 0U;

    assert(zbtc_health_build_response(
        (const uint8_t *)request, sizeof(request) - 1U,
        NULL, response, sizeof(response), &response_length));
    assert(strstr(response, "404 Not Found") != NULL);
}

int main(void)
{
    test_health_response();
    test_reject_unapproved_origin();
    test_reject_unterminated_and_oversized_requests();
    test_unknown_route();
    (void)puts("ZBTC health server tests passed");
    return 0;
}
