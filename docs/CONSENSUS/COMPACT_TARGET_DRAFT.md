# Compact Proof-of-Work Target — Draft

**Status:** Candidate primitive. Not an activated consensus rule.

## Representation

The current implementation converts a 32-bit compact target into a 32-byte big-endian unsigned integer. It rejects zero, negative encodings, overflow, and non-canonical encodings. Encoding a target produces the canonical compact representation.

A proof hash is the 32-byte SHA-256d output interpreted using Bitcoin-style little-endian integer order. The proof passes when that integer is less than or equal to the decoded target.

## Implemented checks

- Zero target rejection.
- Sign-bit rejection.
- 256-bit overflow rejection.
- Canonical compact representation round-trip.
- Explicit 256-bit target comparison.
- Inclusive hash-versus-target comparison.

## Consensus decisions still open

- Network proof-of-work limit and its compact encoding.
- Whether compact-target canonicalization is the intended permanent wire rule.
- Difficulty adjustment and ASERT anchor/half-life/formula.
- Retarget transition behavior and timestamp bounds.
- AuxPoW proof validation and whether the same target applies to parent and child proofs.
- Genesis target and activation height.
- Cross-implementation vectors for edge encodings and target boundaries.

The target codec does not calculate difficulty, select a chain, validate timestamps, or validate an AuxPoW proof. Those are separate consensus responsibilities.
