#include "zbtc/base/checked.h"

#include <stdint.h>

bool zbtc_u64_add(uint64_t left, uint64_t right, uint64_t *result)
{
    if (result == NULL || right > UINT64_MAX - left) {
        return false;
    }
    *result = left + right;
    return true;
}

bool zbtc_u64_sub(uint64_t left, uint64_t right, uint64_t *result)
{
    if (result == NULL || right > left) {
        return false;
    }
    *result = left - right;
    return true;
}

bool zbtc_u64_mul(uint64_t left, uint64_t right, uint64_t *result)
{
    if (result == NULL || (left != 0U && right > UINT64_MAX / left)) {
        return false;
    }
    *result = left * right;
    return true;
}

bool zbtc_size_add(size_t left, size_t right, size_t *result)
{
    if (result == NULL || right > SIZE_MAX - left) {
        return false;
    }
    *result = left + right;
    return true;
}

bool zbtc_size_mul(size_t left, size_t right, size_t *result)
{
    if (result == NULL || (left != 0U && right > SIZE_MAX / left)) {
        return false;
    }
    *result = left * right;
    return true;
}
