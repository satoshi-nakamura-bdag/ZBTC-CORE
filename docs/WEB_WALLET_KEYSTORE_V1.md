# ZBTC Web Wallet Keystore V1

## Scope

The browser wallet V1 milestone creates an Ed25519 keypair locally using the
browser Web Crypto API and exports an encrypted backup file. Restore decrypts
that file in the browser and verifies that the imported private key matches
the recorded public key.

This is a key-management milestone only. It does not define a ZBTC address,
derive a transaction key path, construct or sign ZBTC transactions, query
balances, or connect to the live P2P network. Do not use it to receive or store
funds until those protocol features and a security review are complete.

## Backup envelope

The JSON backup uses the following fixed identifiers:

- Format: `ZBTC-WEB-KEYSTORE-V1`
- Key algorithm: Ed25519
- KDF: PBKDF2-HMAC-SHA-256, 600,000 iterations
- Encryption: AES-256-GCM
- Salt: 16 random bytes
- IV: 12 random bytes
- Ciphertext: PKCS#8 encoded Ed25519 private key plus the GCM authentication tag
- Public key: 32-byte raw Ed25519 public key encoded as lowercase hexadecimal

The passphrase is never written into the backup. The private key is never
written to localStorage, sent to a node, or transmitted to ChatGPT. The
decrypted private key is imported as a non-extractable in-memory CryptoKey.
Reloading or closing the page ends the active wallet session; the user must
restore from the encrypted backup.

## Compatibility

This browser backup format is intentionally versioned separately from the
native C keystore. The native keystore currently uses scrypt and a 32-byte
wallet seed; this browser format uses PBKDF2 and a PKCS#8 Ed25519 private key.
Do not assume the two formats are interchangeable. A reviewed migration
format is required before cross-client import/export is supported.

## Network status

The web page no longer asks users to enter an arbitrary node URL. Browser
P2P is not available yet: the repository has node-side TCP transport, but
does not yet provide a browser-compatible secure WebSocket transport, peer
discovery, bootstrap peers, or header synchronization. The UI must report this
limitation and must not claim that a network connection exists.

## Security notes

- Use HTTPS in deployment; Web Crypto key generation is restricted to secure
  contexts (localhost is allowed for development).
- The user must keep an independent copy of the encrypted backup and its
  passphrase. Losing either can make the key unrecoverable.
- Browser memory and same-origin script execution are not hardware-backed
  storage. A compromised page or browser extension may expose an unlocked
  wallet.
- PBKDF2 parameters and the envelope are versioned; changes require a new
  format identifier and test vectors.
- No seed phrase or mnemonic is presented because ZBTC mnemonic derivation and
  address standards have not yet been specified.
