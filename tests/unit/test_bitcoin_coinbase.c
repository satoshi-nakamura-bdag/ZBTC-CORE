#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/bitcoin/coinbase.h"
#include "zbtc/crypto/hash.h"

int main(void)
{
    static const uint8_t legacy[] = {
        1,0,0,0, 1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0xff,0xff,0xff,0xff, 3,1,2,3, 0xff,0xff,0xff,0xff,
        1, 1,0,0,0,0,0,0,0, 1,0x51, 0,0,0,0
    };
    static const uint8_t segwit[] = {
        1,0,0,0, 0,1, 1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0xff,0xff,0xff,0xff, 3,1,2,3, 0xff,0xff,0xff,0xff,
        1, 1,0,0,0,0,0,0,0, 1,0x51,
        1,32,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0
    };
    uint8_t scratch[sizeof(segwit)];
    uint8_t actual[32];
    uint8_t expected[32];

    assert(zbtc_bitcoin_coinbase_txid(legacy, sizeof(legacy),
                                      scratch, sizeof(scratch), actual));
    assert(zbtc_sha256d(legacy, sizeof(legacy), expected));
    assert(memcmp(actual, expected, sizeof(actual)) == 0);

    assert(zbtc_bitcoin_coinbase_txid(segwit, sizeof(segwit),
                                      scratch, sizeof(scratch), actual));
    assert(zbtc_sha256d(legacy, sizeof(legacy), expected));
    assert(memcmp(actual, expected, sizeof(actual)) == 0);

    assert(!zbtc_bitcoin_coinbase_txid(legacy, sizeof(legacy) - 1U,
                                       scratch, sizeof(scratch), actual));
    assert(!zbtc_bitcoin_coinbase_txid(legacy, sizeof(legacy),
                                       scratch, sizeof(legacy) - 1U, actual));
    assert(!zbtc_bitcoin_coinbase_txid(legacy, sizeof(legacy),
                                       scratch, sizeof(scratch), NULL));
    return 0;
}
