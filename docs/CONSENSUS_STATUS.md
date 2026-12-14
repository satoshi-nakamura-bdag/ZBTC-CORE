# Consensus Design and Status

## Current status

Consensus is not implemented. The repository bootstrap is not a node and must not be used to mine or validate a live network.

## Design direction

- Proof of Work.
- SHA-256d.
- Bitcoin merged mining through AuxPoW.
- ZBTC-specific difficulty, rewards, and chain rules.
- ASERT difficulty adjustment.
- A one-second target block interval, subject to simulation and testnet evidence.

## Parameters not yet frozen

The following require formal specification and test vectors before consensus activation:

- Genesis header, timestamp, nonce, target, and initial chain state.
- Network identifiers, message magic, ports, address prefixes, and seed nodes.
- Proof-of-work limit and compact-target validation.
- ASERT anchor, half-life, fixed-point formula, clamps, and timestamp rules.
- AuxPoW chain ID, commitment marker/encoding, merkle-tree rules, parent coinbase proof, and replay protections.
- Block size/weight and transaction limits.
- Fork choice, reorganization limits/policy, and stale-block behavior.
- Coinbase maturity, fees, subsidy, and emission rounding.
- Activation heights and upgrade/versioning rules.

## Required validation

Each consensus rule needs normative documentation, positive and negative test vectors, boundary tests, fuzz coverage where applicable, and cross-platform deterministic results. Simulation must assess propagation and reorganization behavior at the proposed block interval.

## Non-goals

- No claim of instant finality.
- No assumption that Bitcoin's inherited parameters are appropriate for ZBTC.
- No consensus dependence on AI services or centralized APIs.
- No activation of unreviewed candidate parameters.
