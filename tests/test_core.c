#include <assert.h>
#include <stdint.h>
#include "zbtc/bytes.h"
#include "zbtc/version.h"

int main(void)
{
    const uint8_t sample[] = {0x5aU, 0x42U, 0x54U, 0x43U};
    const zbtc_bytes_view valid = {sample, sizeof(sample)};
    const zbtc_bytes_view empty = {NULL, 0U};
    const zbtc_bytes_view invalid = {NULL, 1U};

    assert(zbtc_bytes_view_is_valid(valid));
    assert(zbtc_bytes_view_is_valid(empty));
    assert(!zbtc_bytes_view_is_valid(invalid));
    assert(zbtc_version() != NULL);
    return 0;
}
