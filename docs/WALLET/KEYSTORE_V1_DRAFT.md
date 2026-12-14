# Wallet Keystore V1 Draft

Status: cryptographic storage primitive; not a complete wallet format.

## Envelope

The fixed-size envelope is 88 bytes:

| Offset | Size | Field |
| ---: | ---: | --- |
| 0 | 8 | Magic: `ZBTCWLT1` |
| 8 | 4 | Version, little-endian; currently 1 |
| 12 | 16 | Random scrypt salt |
| 28 | 12 | Random AES-GCM nonce |
| 40 | 32 | Encrypted 32-byte wallet seed |
| 72 | 16 | AES-256-GCM authentication tag |

The first 40 bytes are authenticated additional data. The KDF parameters are fixed by version 1: scrypt N=32768, r=8, p=1, with a 64 MiB maximum-memory limit. The derived 32-byte key is used with AES-256-GCM.

## Security behavior

- Salt and nonce are generated with OpenSSL `RAND_bytes`.
- Authentication failure, a wrong passphrase, unsupported versions, and malformed headers are rejected.
- Decryption copies the seed to caller memory only after successful tag verification.
- Temporary derived keys and plaintext buffers are cleansed before return.
- Passphrases are byte strings. The user interface must enforce a strong passphrase policy and avoid logging or retaining passphrases.

## Limitations and requirements before production

This module does not derive signing keys, define addresses, sign transactions, lock memory, protect against a compromised process, or provide platform-backed secure storage. It does not define backup, recovery, hardware-wallet, biometric, or multi-device behavior. Production wallet integration requires threat modeling, independent cryptographic review, platform-specific storage controls, and recovery testing.

The developer's 1,100,000 ZBTC allocation must not be represented by a hard-coded private key or address. It remains under the developer's own key control, without lockup or vesting, and its final genesis output depends on the approved genesis specification.
