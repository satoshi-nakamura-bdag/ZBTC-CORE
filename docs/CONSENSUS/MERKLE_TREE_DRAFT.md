# ZBTC Transaction Merkle Tree — Draft

**Status:** Draft implementation primitive, not a complete block-validation rule.

The current helper computes a duplicate-last binary Merkle tree. Each parent is SHA-256d of the 64-byte concatenation of its left and right 32-byte child hashes. If a level has an odd number of nodes, the final node is paired with itself.

The helper reports a mutation flag when two real sibling nodes at a level are equal. The synthetic duplicate-last pair for an odd-width level does not itself set the mutation flag.

## Memory and safety

The caller supplies bounded scratch storage with capacity for at least the initial leaf count. The helper performs no dynamic allocation and checks the scratch-size multiplication before copying input hashes.

## Consensus rules still open

- Transaction identifier definition and byte order.
- Coinbase transaction position and block transaction-count limits.
- Empty-block and coinbase-only block rules.
- Merkle mutation rejection policy.
- Commitment to witness, shielded, or auxiliary transaction data, if later introduced.
- Test vectors for all tree widths and mutation cases.

This helper does not validate transactions, construct blocks, or validate a block header's Merkle root.
