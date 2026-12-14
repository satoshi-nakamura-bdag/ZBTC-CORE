# Ed25519 Signing Primitives V1 (Draft)

**Status:** Experimental low-level wallet primitive. Not a production wallet specification.

## Scope

This document describes the OpenSSL-backed Ed25519 public-key derivation, signing, and verification helpers in ZBTC-CORE. The API accepts a 32-byte raw Ed25519 private seed. That value is not a wallet master seed and must not be treated as one.

## Explicit non-goals

This primitive does not define or implement:

- Wallet master-seed generation or hierarchical key derivation.
- BIP32, SLIP-0010, or any other derivation path or compatibility promise.
- ZBTC public-key/address encoding or address checksums.
- Transaction signature hashing, domain separation, replay protection, or script authorization.
- Key backup, recovery, hardware-wallet support, or secure user-interface flows.
- Post-quantum signatures or hybrid signatures.

## Security requirements for integration

1. Keep private seeds in protected memory as far as the platform permits and cleanse temporary secret buffers.
2. Never log, serialize, or expose private seeds through diagnostics.
3. Select and review a deterministic wallet derivation specification before deriving user keys.
4. Define transaction-specific signature preimages and domain separation before signing consensus transactions.
5. Add known-answer vectors, negative tests, fuzzing, and independent cryptographic review.
6. Do not reuse Ed25519 keys for unrelated protocols or key-agreement operations.
7. Treat OpenSSL/provider availability and supported algorithm configuration as explicit runtime requirements.

## API behavior

- Public-key derivation writes the output only after successful derivation.
- Signing writes the signature only after successful signing.
- Verification returns false for malformed inputs or invalid signatures.
- Empty messages are permitted; a null message pointer is accepted only when the length is zero.

## Release gate

This draft and its primitive tests do not make the ZBTC wallet production-ready. Mainnet activation requires a reviewed wallet derivation and address specification, transaction authorization integrated with consensus validation, recovery testing, threat modeling, and security review.
