#ifndef ZBTC_WALLET_SIGNING_H
#define ZBTC_WALLET_SIGNING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZBTC_WALLET_ED25519_SEED_SIZE 32U
#define ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE 32U
#define ZBTC_WALLET_ED25519_SIGNATURE_SIZE 64U

/*
 * Low-level Ed25519 primitives backed by OpenSSL.
 * The 32-byte input is a raw Ed25519 private seed, not a wallet master seed.
 * Key derivation, path semantics, address encoding and transaction signing
 * domains are intentionally not defined by this interface.
 */
bool zbtc_wallet_ed25519_public_key(
    const uint8_t private_seed[ZBTC_WALLET_ED25519_SEED_SIZE],
    uint8_t public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE]);

bool zbtc_wallet_ed25519_sign(
    const uint8_t private_seed[ZBTC_WALLET_ED25519_SEED_SIZE],
    const uint8_t *message,
    size_t message_length,
    uint8_t signature[ZBTC_WALLET_ED25519_SIGNATURE_SIZE]);

bool zbtc_wallet_ed25519_verify(
    const uint8_t public_key[ZBTC_WALLET_ED25519_PUBLIC_KEY_SIZE],
    const uint8_t *message,
    size_t message_length,
    const uint8_t signature[ZBTC_WALLET_ED25519_SIGNATURE_SIZE]);

#endif
