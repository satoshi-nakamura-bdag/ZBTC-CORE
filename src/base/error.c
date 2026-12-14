#include "zbtc/base/error.h"

const char *zbtc_error_string(zbtc_error error)
{
    switch (error) {
    case ZBTC_ERROR_NONE:
        return "no error";
    case ZBTC_ERROR_INVALID_ARGUMENT:
        return "invalid argument";
    case ZBTC_ERROR_OUT_OF_RANGE:
        return "value out of range";
    case ZBTC_ERROR_OVERFLOW:
        return "arithmetic overflow";
    case ZBTC_ERROR_UNDERFLOW:
        return "arithmetic underflow";
    case ZBTC_ERROR_INSUFFICIENT_CAPACITY:
        return "insufficient capacity";
    case ZBTC_ERROR_MALFORMED_DATA:
        return "malformed data";
    case ZBTC_ERROR_UNSUPPORTED_VERSION:
        return "unsupported version";
    case ZBTC_ERROR_CRYPTO_FAILURE:
        return "cryptographic operation failed";
    case ZBTC_ERROR_IO_FAILURE:
        return "input/output operation failed";
    case ZBTC_ERROR_INTERNAL:
        return "internal error";
    default:
        return "unknown error";
    }
}
