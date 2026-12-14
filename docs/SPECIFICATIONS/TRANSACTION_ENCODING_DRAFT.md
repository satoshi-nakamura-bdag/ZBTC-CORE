# ZBTC Transaction Encoding — Draft

**Status:** Draft engineering format only. This document is not a frozen consensus rule.

## 1. Scope

This draft defines the byte layout currently implemented by the transaction serializer and bounded decoder. It does not define transaction authorization, script execution, transaction identifiers, mempool policy, fees, or block validity.

## 2. Integer encoding

All integer fields are unsigned and encoded in little-endian byte order.

| Field | Width |
|---|---:|
| Transaction version | 4 bytes |
| Input count | 4 bytes |
| Previous transaction identifier | 32 bytes |
| Previous output index | 4 bytes |
| Output count | 4 bytes |
| Output amount in base units | 8 bytes |
| Locking script length | 4 bytes |
| Locking script | Variable, length-prefixed |
| Lock time | 4 bytes |

## 3. Field order

1. Version.
2. Input count.
3. Each input in array order: previous transaction identifier, previous output index.
4. Output count.
5. Each output in array order: amount, script length, script bytes.
6. Lock time.

There are no optional fields or padding bytes in this draft. The decoder rejects trailing bytes.

## 4. Current implementation bounds

- Transaction identifier field: 32 bytes.
- Inputs: 1 through 100.
- Outputs: 1 through 100.
- Script size per output: 0 through 10,000 bytes.
- Serialized transaction maximum: 1,048,576 bytes.
- Monetary precision: 100,000,000 base units per ZBTC.
- Maximum monetary value: 2,100,000,000,000,000 base units.

The decoder requires caller-owned bounded arrays for inputs and outputs and caller-owned script storage. It does not allocate memory. Scratch buffers may be partially modified on failure; the destination transaction object and consumed-length output are assigned only after complete parsing and structural validation.

## 5. Structural validation currently performed

- Non-null transaction, input, and output arrays.
- Non-zero bounded input and output counts.
- No duplicate input outpoints within one transaction.
- Valid script byte views and per-script size limits.
- Positive output amounts not exceeding the monetary maximum.
- Sum of outputs does not exceed the monetary maximum.
- Complete decoding with no trailing bytes.

The UTXO prototype separately checks that referenced outputs exist, rejects already-spent inputs, and ensures total outputs do not exceed total inputs.

## 6. Decisions still required before consensus activation

- Transaction identifier hashing and domain separation.
- Signature and public-key encoding.
- Script language, opcode set, execution limits, and authorization semantics.
- Version compatibility and upgrade rules.
- Lock-time and sequence semantics.
- Coinbase transaction representation and maturity.
- Fee calculation, dust policy, and transaction weight/size accounting.
- Canonical rules for empty scripts and any future witness or shielded fields.
- Malleability rules and exact signing preimage.
- Positive, negative, boundary, and cross-implementation test vectors.

No current draft transaction is a production-valid payment solely because it passes the structural validator. Script authorization is not implemented.

## 7. Compatibility policy

Any consensus activation requires a separately reviewed, versioned specification and test vectors. Changes to field order, widths, bounds, hashing, or authorization semantics must not be silently introduced into an activated format.
