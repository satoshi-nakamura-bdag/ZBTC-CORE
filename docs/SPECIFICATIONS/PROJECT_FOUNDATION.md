# ZBTC Protocol Foundation

**Status:** Engineering baseline draft. This document is not a frozen consensus specification.

## 1. Project boundary

ZBTC is an independent peer-to-peer electronic cash system. All protocol components must directly support issuance, ownership, transfer, validation, privacy, or security of ZBTC. The implementation language is portable C17.

## 2. Implementation rules

- Consensus-relevant arithmetic uses fixed-width integer types.
- Arithmetic that can overflow or underflow must use checked operations.
- Network and disk data are untrusted and must be parsed with explicit bounds.
- Serialized consensus data must have a canonical, versioned representation.
- Consensus behavior must not depend on floating-point arithmetic, locale, platform byte order, or undefined behavior.
- Cryptographic primitives must come from maintained, reviewed implementations. ZBTC will not invent production cryptography.
- User interfaces, RPC, wallet presentation, and operating-system integrations must remain outside the consensus core.
- A feature is not complete until its specification, implementation, positive and negative tests, and failure behavior are reviewed.

## 3. Source organization

- `include/zbtc/base` and `src/base`: shared errors, checked arithmetic, and platform-neutral primitives.
- `include/zbtc/crypto` and `src/crypto`: reviewed cryptographic provider adapters.
- `include/zbtc/serialization` and `src/serialization`: canonical wire and storage encodings.
- `transaction`, `ledger`, `block`, `consensus`, `pow`, `difficulty`, `auxpow`, `chain`, `p2p`, and `wallet`: isolated protocol domains.
- `tests/unit`, `tests/integration`, `tests/vectors`, `tests/fuzz`, and `tests/regression`: layered verification.

Modules may be introduced incrementally. Directory names do not imply that a subsystem is implemented.

## 4. Monetary invariants

- Maximum supply target: 21,000,000 ZBTC.
- Precision: 8 decimal places.
- Base units per ZBTC: 100,000,000.
- Maximum supply in base units: 2,100,000,000,000,000.
- The planned 1,100,000 ZBTC developer allocation is included within the maximum supply.

The emission curve, initial subsidy, reduction schedule, genesis allocation, fee rules, and rounding behavior remain unspecified. No subsidy or genesis amount may be activated until the complete integer schedule proves supply conservation and has boundary test vectors.

## 5. Consensus direction — not activated

The current research direction is SHA-256d Proof of Work, optional Bitcoin AuxPoW merged mining, and ASERT difficulty adjustment. A one-second block interval is only a target for simulation. Chain selection, proof limits, target encoding, ASERT anchor and integer formula, AuxPoW commitments, genesis, and reorganization policy remain open.

No current code implements production consensus, mining, or a live chain.

## 6. Privacy and post-quantum direction

Transparent payments are the initial engineering baseline. Optional shielded payments require selection and review of an established proof system. ZBTC-Q is a cryptographic-agility and post-quantum migration research program. The current software is not quantum-resistant and does not provide shielded payments.

## 7. Release gates

1. Normative protocol specifications and test vectors.
2. Portable base and cryptographic provider layers.
3. Canonical transactions and fully authorized UTXO state transitions.
4. Block, proof-of-work, difficulty, and merged-mining validation.
5. Persistent chain state, synchronization, and reorganization safety.
6. P2P network, wallet, RPC, and mining interfaces.
7. Public testnet, adversarial testing, fuzzing, and cross-platform validation.
8. Independent security review and explicit mainnet readiness approval.

Passing a compiler or unit-test job is necessary but never sufficient for mainnet readiness.
