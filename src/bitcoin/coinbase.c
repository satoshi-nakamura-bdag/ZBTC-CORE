#include "zbtc/bitcoin/coinbase.h"

#include <string.h>

#include "zbtc/crypto/hash.h"

typedef struct cursor {
    const uint8_t *data;
    size_t length;
    size_t offset;
} cursor;

static bool take(cursor *c, size_t n, const uint8_t **out)
{
    if (c == NULL || out == NULL || c->offset > c->length ||
        n > c->length - c->offset) return false;
    *out = c->data + c->offset;
    c->offset += n;
    return true;
}

static bool compact_size(cursor *c, uint64_t *value, size_t *encoded_length)
{
    const uint8_t *p;
    uint64_t v;
    if (!take(c, 1U, &p)) return false;
    if (p[0] < 253U) {
        v = p[0];
        if (encoded_length != NULL) *encoded_length = 1U;
    } else if (p[0] == 253U) {
        if (!take(c, 2U, &p)) return false;
        v = (uint64_t)p[0] | ((uint64_t)p[1] << 8U);
        if (v < 253U) return false;
        if (encoded_length != NULL) *encoded_length = 3U;
    } else if (p[0] == 254U) {
        if (!take(c, 4U, &p)) return false;
        v = (uint64_t)p[0] | ((uint64_t)p[1] << 8U) |
            ((uint64_t)p[2] << 16U) | ((uint64_t)p[3] << 24U);
        if (v <= UINT16_MAX) return false;
        if (encoded_length != NULL) *encoded_length = 5U;
    } else {
        if (!take(c, 8U, &p)) return false;
        v = (uint64_t)p[0] | ((uint64_t)p[1] << 8U) |
            ((uint64_t)p[2] << 16U) | ((uint64_t)p[3] << 24U) |
            ((uint64_t)p[4] << 32U) | ((uint64_t)p[5] << 40U) |
            ((uint64_t)p[6] << 48U) | ((uint64_t)p[7] << 56U);
        if (v <= UINT32_MAX) return false;
        if (encoded_length != NULL) *encoded_length = 9U;
    }
    *value = v;
    return true;
}

static bool append(uint8_t *dst, size_t cap, size_t *used,
                   const uint8_t *src, size_t n)
{
    if (*used > cap || n > cap - *used) return false;
    if (n != 0U) memcpy(dst + *used, src, n);
    *used += n;
    return true;
}

static bool skip_vector(cursor *c, uint64_t count, size_t max_count,
                        size_t max_item)
{
    uint64_t i;
    const uint8_t *ignored;
    if (count > (uint64_t)max_count) return false;
    for (i = 0U; i < count; ++i) {
        uint64_t n;
        if (!compact_size(c, &n, NULL) || n > (uint64_t)max_item ||
            n > (uint64_t)(c->length - c->offset) ||
            !take(c, (size_t)n, &ignored)) return false;
    }
    return true;
}

bool zbtc_bitcoin_coinbase_txid(
    const uint8_t *raw, size_t raw_length, uint8_t *scratch,
    size_t scratch_capacity, uint8_t txid[32])
{
    cursor c;
    const uint8_t *p;
    uint64_t input_count, output_count, script_length;
    uint64_t i, witness_count, total_value = 0U;
    size_t stripped_length = 0U, count_size;
    bool has_witness = false;

    if (raw == NULL || scratch == NULL || txid == NULL ||
        raw_length < 10U || raw_length > ZBTC_BITCOIN_TX_MAX_SIZE ||
        scratch_capacity < raw_length) return false;
    c.data = raw;
    c.length = raw_length;
    c.offset = 0U;

    if (!take(&c, 4U, &p) ||
        !append(scratch, scratch_capacity, &stripped_length, p, 4U)) return false;

    if (c.offset + 2U <= c.length && c.data[c.offset] == 0U) {
        if (c.data[c.offset + 1U] != 1U) return false;
        c.offset += 2U;
        has_witness = true;
    }

    if (!compact_size(&c, &input_count, &count_size) ||
        input_count != 1U ||
        !append(scratch, scratch_capacity, &stripped_length,
                raw + (has_witness ? 6U : 4U), count_size)) return false;

    /* Coinbase prevout: 32 zero bytes followed by 0xffffffff. */
    if (!take(&c, 36U, &p)) return false;
    for (i = 0U; i < 32U; ++i) if (p[i] != 0U) return false;
    if (p[32] != 0xffU || p[33] != 0xffU ||
        p[34] != 0xffU || p[35] != 0xffU ||
        !append(scratch, scratch_capacity, &stripped_length, p, 36U)) return false;

    if (!compact_size(&c, &script_length, &count_size) ||
        script_length < ZBTC_BITCOIN_COINBASE_SCRIPT_MIN ||
        script_length > ZBTC_BITCOIN_COINBASE_SCRIPT_MAX ||
        !append(scratch, scratch_capacity, &stripped_length,
                raw + c.offset - count_size, count_size) ||
        !take(&c, (size_t)script_length, &p) ||
        !append(scratch, scratch_capacity, &stripped_length, p,
                (size_t)script_length)) return false;

    if (!take(&c, 4U, &p) ||
        !append(scratch, scratch_capacity, &stripped_length, p, 4U)) return false;

    if (!compact_size(&c, &output_count, &count_size) ||
        output_count == 0U || output_count > ZBTC_BITCOIN_MAX_OUTPUTS ||
        !append(scratch, scratch_capacity, &stripped_length,
                raw + c.offset - count_size, count_size)) return false;

    for (i = 0U; i < output_count; ++i) {
        uint64_t value, output_script_length;
        if (!take(&c, 8U, &p) ||
            !append(scratch, scratch_capacity, &stripped_length, p, 8U)) return false;
        value = (uint64_t)p[0] | ((uint64_t)p[1] << 8U) |
                ((uint64_t)p[2] << 16U) | ((uint64_t)p[3] << 24U) |
                ((uint64_t)p[4] << 32U) | ((uint64_t)p[5] << 40U) |
                ((uint64_t)p[6] << 48U) | ((uint64_t)p[7] << 56U);
        if (value > UINT64_C(2100000000000000) ||
            total_value > UINT64_C(2100000000000000) - value ||
            !compact_size(&c, &output_script_length, &count_size) ||
            output_script_length > ZBTC_BITCOIN_MAX_SCRIPT_SIZE ||
            !append(scratch, scratch_capacity, &stripped_length,
                    raw + c.offset - count_size, count_size) ||
            !take(&c, (size_t)output_script_length, &p) ||
            !append(scratch, scratch_capacity, &stripped_length, p,
                    (size_t)output_script_length)) return false;
        total_value += value;
    }

    if (has_witness) {
        if (!compact_size(&c, &witness_count, NULL) || witness_count > 100000U)
            return false;
        if (!skip_vector(&c, witness_count, 100000U, ZBTC_BITCOIN_TX_MAX_SIZE))
            return false;
    }

    if (!take(&c, 4U, &p) ||
        !append(scratch, scratch_capacity, &stripped_length, p, 4U) ||
        c.offset != c.length) return false;

    return zbtc_sha256d(scratch, stripped_length, txid);
}
