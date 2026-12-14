# Consensus Design and Status

## Current status

Consensus is not complete. The repository contains tested consensus-related primitives, but it is not yet a complete validating node and must not be used to mine or validate a live network.

## Implemented primitives

- SHA-256d through the OpenSSL cryptographic adapter.
- 80-byte block-header serialization, deserialization, and hashing.
- Canonical compact-target decoding/encoding and target-limit comparison.
- Context-free header proof-of-work check: compact target validity, configured PoW limit, and SHA-256d hash comparison.
- Bounded CPU nonce scanning over caller-supplied header and target; this is not a block-template or mining service.
- Merkle root and branch verification, including mutation detection.
- Block transaction commitment checks against the header Merkle root.
- Bitcoin coinbase parsing and partial AuxPoW Merkle/commitment helpers.
- Integer ASERT calculation with imported upstream QA vectors.

The in-memory block index records connected headers and retains competing branches, but does not calculate cumulative work or choose an active chain. These are component-level checks. They do not collectively implement contextual consensus or chain validation.

## Design direction

- Proof of Work using SHA-256d.
- Bitcoin merged mining through AuxPoW, subject to a frozen ZBTC-specific proof format.
- ZBTC-specific difficulty, rewards, and chain rules.
- ASERT difficulty adjustment, pending parameter selection and simulation.
- A one-second target block interval, subject to propagation, reorganization, and testnet evidence.

## Parameters not yet frozen

The following require formal specification and test vectors before consensus activation:

- Genesis header, timestamp, nonce, target, initial chain state, and genesis allocation outputs.
- Network identifiers, message magic, ports, address prefixes, and seed nodes.
- Proof-of-work limit and activation/transition rules.
- ASERT anchor, half-life, fixed-point formula, clamps, and timestamp rules.
- AuxPoW chain ID, commitment marker/encoding, Merkle-tree rules, parent coinbase proof, and replay protections.
- Block size/weight and transaction limits.
- Transaction signature hashing, script rules, and witness/shielded commitments.
- Fork choice, reorganization limits/policy, and stale-block behavior.
- Coinbase maturity, fees, subsidy, emission curve, tail policy, and rounding.
- Activation heights and upgrade/versioning rules.

## Required validation

Each consensus rule needs normative documentation, positive and negative test vectors, boundary tests, fuzz coverage where applicable, and cross-platform deterministic results. Simulation must assess propagation and reorganization behavior at the proposed block interval. Full block validation must apply all checks atomically to chain state and support deterministic recovery/reorganization.

## Non-goals

- No claim of instant finality.
- No assumption that Bitcoin's inherited parameters are appropriate for ZBTC.
- No consensus dependence on AI services or centralized APIs.
- No activation of unreviewed candidate parameters.
