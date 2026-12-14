#include <assert.h>
#include <stdint.h>

#include "zbtc/crypto/hash.h"

int main(void)
{
    static const uint8_t empty_sha256d[ZBTC_SHA256_SIZE] = {
        0x5dU, 0xf6U, 0xe0U, 0xe2U, 0x76U, 0x13U, 0x59U, 0xd3U,
        0x0aU, 0x82U, 0x75U, 0x05U, 0x8eU, 0x29U, 0x9fU, 0xccU,
        0x03U, 0x81U, 0x53U, 0x45U, 0x45U, 0xf5U, 0x5cU, 0xf4U,
        0x3eU, 0x41U, 0x98U, 0x3fU, 0x5dU, 0x4cU, 0x94U, 0x56U
    };
    uint8_t output[ZBTC_SHA256_SIZE];

    assert(zbtc_sha256d(NULL, 0U, output));
    for (size_t i = 0U; i < ZBTC_SHA256_SIZE; ++i) {
        assert(output[i] == empty_sha256d[i]);
    }
    assert(!zbtc_sha256d(NULL, 1U, output));
    assert(!zbtc_sha256d(NULL, 0U, NULL));
    return 0;
}
