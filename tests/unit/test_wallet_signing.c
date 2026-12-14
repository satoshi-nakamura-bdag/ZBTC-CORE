#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/wallet/signing.h"

int main(void)
{
    uint8_t seed[ZBTC_WALLET_ED25519_SEED_SIZE];
    uint8_t other_seed[ZBTC_WALLET_ED25519_SEED_SIZE];
    uint8_t public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE];
    uint8_t other_public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE];
    uint8_t signature[ZBTC_WALLET_ED25519_SIGNATURE_SIZE];
    uint8_t unchanged[ZBTC_WALLET_ED25519_SIGNATURE_SIZE];
    const uint8_t message[] = "ZBTC wallet signing primitive";
    const uint8_t altered[] = "ZBTC wallet signing primitive!";
    size_t i;

    for (i = 0U; i < sizeof(seed); ++i) {
        seed[i] = (uint8_t)i;
        other_seed[i] = (uint8_t)(i + 1U);
    }

    memset(public_key, 0xa5, sizeof(public_key));
    assert(zbtc_wallet_ed25519_public_key(seed, public_key));
    assert(zbtc_wallet_ed25519_public_key(other_seed, other_public_key));
    assert(memcmp(public_key, other_public_key, sizeof(public_key)) != 0);

    memset(signature, 0, sizeof(signature));
    assert(zbtc_wallet_ed25519_sign(
        seed, message, sizeof(message) - 1U, signature));
    assert(zbtc_wallet_ed25519_verify(
        public_key, message, sizeof(message) - 1U, signature));
    assert(!zbtc_wallet_ed25519_verify(
        public_key, altered, sizeof(altered) - 1U, signature));
    assert(!zbtc_wallet_ed25519_verify(
        other_public_key, message, sizeof(message) - 1U, signature));

    memset(unchanged, 0x5a, sizeof(unchanged));
    assert(!zbtc_wallet_ed25519_sign(seed, NULL, 1U, unchanged));
    for (i = 0U; i < sizeof(unchanged); ++i) {
        assert(unchanged[i] == 0x5aU);
    }
    assert(!zbtc_wallet_ed25519_public_key(NULL, public_key));
    assert(!zbtc_wallet_ed25519_verify(
        public_key, NULL, 1U, signature));

    return 0;
}
