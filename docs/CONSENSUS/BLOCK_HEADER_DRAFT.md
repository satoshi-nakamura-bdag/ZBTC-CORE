# ZBTC Block Header — Draft

**Status:** Draft encoding primitive. No consensus activation is implied.

## Layout

The current engineering draft uses an 80-byte header:

| Offset | Field | Encoding | Size |
|---:|---|---|---:|
| 0 | Version | Unsigned little-endian | 4 |
| 4 | Previous block hash | 32 raw hash bytes | 32 |
| 36 | Transaction Merkle root | 32 raw hash bytes | 32 |
| 68 | Timestamp | Unsigned little-endian | 4 |
| 72 | Compact target | Unsigned little-endian | 4 |
| 76 | Nonce | Unsigned little-endian | 4 |

The draft block identifier is SHA-256d of the exact 80 serialized header bytes.

## Not yet specified

- Version-bit assignments and activation rules.
- Canonical compact-target decoding, negative/overflow rejection, and proof-of-work limit.
- Timestamp validity, median-time-past, future-time allowance, and clock-drift handling.
- Transaction identifier and Merkle tree construction, including odd-leaf behavior and mutation detection.
- Coinbase rules, subsidy, fees, and transaction ordering.
- AuxPoW proof envelope, parent header, coinbase commitment, both Merkle branches, chain identifier, and replay protection.
- Header chain selection, tie-breaking, and reorganization policy.
- Maximum block size/weight and transaction count.
- Genesis header and network-specific constants.

A serialized header is not valid merely because it can be decoded or hashed. Consensus validation must enforce every contextual rule and be backed by positive, negative, boundary, and cross-implementation vectors.
