#include <assert.h>
#include <stdint.h>

#include "zbtc/base/checked.h"
#include "zbtc/base/error.h"

int main(void)
{
    uint64_t value64 = 0U;
    size_t value_size = 0U;

    assert(zbtc_u64_add(2U, 3U, &value64));
    assert(value64 == 5U);
    assert(!zbtc_u64_add(UINT64_MAX, 1U, &value64));
    assert(!zbtc_u64_add(1U, 1U, NULL));

    assert(zbtc_u64_sub(5U, 3U, &value64));
    assert(value64 == 2U);
    assert(!zbtc_u64_sub(0U, 1U, &value64));

    assert(zbtc_u64_mul(7U, 9U, &value64));
    assert(value64 == 63U);
    assert(!zbtc_u64_mul(UINT64_MAX, 2U, &value64));
    assert(zbtc_u64_mul(0U, UINT64_MAX, &value64));
    assert(value64 == 0U);

    assert(zbtc_size_add(4U, 6U, &value_size));
    assert(value_size == 10U);
    assert(!zbtc_size_add(SIZE_MAX, 1U, &value_size));
    assert(zbtc_size_mul(3U, 4U, &value_size));
    assert(value_size == 12U);
    assert(!zbtc_size_mul(SIZE_MAX, 2U, &value_size));

    assert(zbtc_error_string(ZBTC_ERROR_NONE) != NULL);
    assert(zbtc_error_string(ZBTC_ERROR_OVERFLOW)[0] == 'a');
    assert(zbtc_error_string((zbtc_error)999) != NULL);
    return 0;
}
