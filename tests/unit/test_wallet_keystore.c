#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "zbtc/wallet/keystore.h"

int main(void)
{
    const uint8_t passphrase[] = "correct horse battery staple";
    const uint8_t wrong_passphrase[] = "incorrect passphrase";
    uint8_t seed[ZBTC_WALLET_SEED_SIZE];
    uint8_t restored[ZBTC_WALLET_SEED_SIZE];
    uint8_t encoded[ZBTC_WALLET_KEYSTORE_SIZE];
    uint8_t tampered[ZBTC_WALLET_KEYSTORE_SIZE];
    uint8_t generated_a[ZBTC_WALLET_SEED_SIZE];
    uint8_t generated_b[ZBTC_WALLET_SEED_SIZE];
    size_t i;

    memset(generated_a, 0xa5, sizeof(generated_a));
    memset(generated_b, 0x5a, sizeof(generated_b));
    assert(zbtc_wallet_seed_generate(generated_a));
    assert(zbtc_wallet_seed_generate(generated_b));
    assert(memcmp(generated_a, generated_b, sizeof(generated_a)) != 0);
    assert(!zbtc_wallet_seed_generate(NULL));

    for (i = 0U; i < sizeof(seed); ++i) {
        seed[i] = (uint8_t)i;
    }
    memset(restored, 0xa5, sizeof(restored));

    assert(zbtc_wallet_keystore_encrypt(
        seed, passphrase, sizeof(passphrase) - 1U, encoded));
    assert(memcmp(encoded, "ZBTCWLT1", 8U) == 0);
    assert(zbtc_wallet_keystore_decrypt(
        encoded, passphrase, sizeof(passphrase) - 1U, restored));
    assert(memcmp(seed, restored, sizeof(seed)) == 0);

    memset(restored, 0xa5, sizeof(restored));
    assert(!zbtc_wallet_keystore_decrypt(
        encoded, wrong_passphrase, sizeof(wrong_passphrase) - 1U, restored));
    for (i = 0U; i < sizeof(restored); ++i) {
        assert(restored[i] == 0xa5U);
    }

    memcpy(tampered, encoded, sizeof(tampered));
    tampered[ZBTC_WALLET_KEYSTORE_SIZE - 1U] ^= 0x01U;
    assert(!zbtc_wallet_keystore_decrypt(
        tampered, passphrase, sizeof(passphrase) - 1U, restored));

    memcpy(tampered, encoded, sizeof(tampered));
    tampered[8U] = 0x02U;
    assert(!zbtc_wallet_keystore_decrypt(
        tampered, passphrase, sizeof(passphrase) - 1U, restored));

    assert(!zbtc_wallet_keystore_encrypt(seed, passphrase, 0U, encoded));
    assert(!zbtc_wallet_keystore_encrypt(seed, NULL, 1U, encoded));
    assert(!zbtc_wallet_keystore_decrypt(encoded, passphrase, 0U, restored));

    return 0;
}
