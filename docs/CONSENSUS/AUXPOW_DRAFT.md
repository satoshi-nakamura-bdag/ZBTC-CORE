# ZBTC AuxPoW and Merged-Mining Proof — Draft

**Status:** Protocol design draft only. No AuxPoW consensus code, wire format, chain identifier, commitment marker, activation rule, or parent-chain parameters are finalized.

## 1. Goal and trust boundary

Auxiliary Proof of Work (AuxPoW) is intended to let miners submit the same SHA-256d work to ZBTC and a compatible parent chain, initially targeting Bitcoin merged mining. ZBTC remains an independent chain: it has its own blocks, transactions, difficulty, issuance, fork choice, and network. The parent chain does not validate or depend on ZBTC.

A ZBTC node must be able to validate the child-chain proof using only the ZBTC block and the attached AuxPoW proof. It must not need an RPC call, trusted pool, parent-chain node, or external service.

A valid AuxPoW proof demonstrates that:
1. The ZBTC child block hash is a leaf in a deterministic auxiliary-chain Merkle tree.
2. That tree root is committed in the parent coinbase input script.
3. The parent coinbase transaction is included at transaction index zero in the parent header's transaction Merkle tree.
4. The parent header's SHA-256d hash meets the ZBTC block target.
5. The chain slot and parent/child chain identifiers satisfy the selected anti-replay rules.

The parent header is proof material, not a claim that the parent block was accepted by the parent network. AuxPoW validation does not independently validate the parent chain's transaction rules, difficulty history, or canonical-chain membership. It verifies the required commitment path and that the parent header hash meets the ZBTC target.

## 2. Hash and byte-order contract

The existing ZBTC SHA-256d adapter returns the 32 digest bytes in SHA-256 output order. The existing target comparison interprets a digest as a Bitcoin-style little-endian integer by comparing its bytes in reverse order against the 256-bit big-endian target.

The AuxPoW implementation must document and test each boundary explicitly:
- Child block hash: raw 32-byte SHA-256d output.
- Parent coinbase txid: SHA-256d of the parent's non-witness transaction serialization, as raw digest bytes.
- Parent header Merkle root: the 32 bytes serialized in the parent header, compared byte-for-byte with the computed coinbase branch root.
- Merkle branch siblings and intermediate nodes: raw digest bytes, concatenated left then right according to the index bit at each level.
- Chain root in the parent coinbase script: the reverse of the raw chain-root digest bytes, matching the established Namecoin merged-mining commitment convention.
- Parent header PoW: calculate SHA-256d over its exact 80-byte serialized header, then compare it to the ZBTC target using the ZBTC target comparator.

No implementation may infer byte order from a displayed hexadecimal string. Dedicated test vectors must cover every conversion.

## 3. Proposed proof payload shape

The following logical fields are proposed. This is not yet a frozen wire encoding:

1. Parent coinbase transaction, including its witness serialization if present.
2. Parent coinbase Merkle branch: a bounded sequence of 32-byte sibling hashes. The coinbase leaf index is fixed to zero and is not transmitted.
3. Auxiliary-chain Merkle branch: a bounded sequence of 32-byte sibling hashes.
4. Auxiliary-chain leaf index, encoded as an unsigned 32-bit little-endian integer.
5. Parent block header: exactly 80 bytes.

The parent coinbase transaction's txid must be computed from its non-witness serialization. A witness transaction's wtxid must never be used for the parent transaction Merkle proof.

The legacy Namecoin serialization includes a redundant parent block hash and an explicit coinbase index. ZBTC should not copy unused or redundant fields: the parent header is already present, and a Bitcoin-style coinbase is always at index zero. A future wire specification must define canonical length encodings, maximum serialized proof size, branch count encodings, and versioning before serialization code is written.

## 4. Parent coinbase requirements

The parent transaction parser must be independent from ZBTC's transaction format and must correctly parse the selected parent chain's transaction serialization, including SegWit marker/flag and witness data.

At minimum, validation must require:
- Exactly one coinbase input.
- A null previous transaction hash and previous output index of `0xffffffff`.
- A coinbase input scriptSig satisfying the parent chain's coinbase script length rules.
- No trailing bytes or non-canonical transaction encodings.
- A bounded transaction size and bounded input/output counts before allocation or hashing.

The coinbase txid is calculated from the transaction with witness data excluded. The parent coinbase Merkle branch is evaluated from index zero; each sibling is therefore on the right. The resulting root must equal the parent header's Merkle root.

## 5. Auxiliary-chain commitment

The proposed Namecoin-compatible commitment is:

`fa be 6d 6d || reverse(chain_merkle_root) || tree_size_le32 || nonce_le32`

The four-byte marker `fa be 6d 6d` is a candidate, not an adopted ZBTC constant. The chain root is computed by starting with the ZBTC child block hash and applying the auxiliary-chain branch according to the supplied index.

The parent coinbase script must contain exactly one accepted merged-mining marker. The marker must immediately precede the 32-byte committed root. The following eight bytes encode the tree size and nonce in little-endian order. The validator must reject a missing marker, duplicate marker, misplaced root, missing suffix, inconsistent tree size, or malformed commitment.

The tree size must equal `2^branch_height`. The branch height must be bounded before shifting or allocating. The supplied leaf index must be less than the tree size and must equal the deterministic index derived from the commitment nonce and ZBTC chain identifier.

Namecoin's current implementation uses the following slot calculation, with 64-bit intermediate arithmetic and a modulus after each linear-congruential step:

`mod = 1 << branch_height`
`r = nonce`
`r = (r * 1103515245 + 12345) % mod`
`r = (r + chain_id)`
`r = (r * 1103515245 + 12345) % mod`

This is a reference behavior, not yet a ZBTC consensus choice. ZBTC must either adopt it exactly with test vectors or specify a new deterministic derivation. It must not mix the 32-bit-overflow and 64-bit-intermediate variants found in older implementations.

## 6. Parent header and proof-of-work validation

After the Merkle and commitment checks:
- Serialize the parent header exactly as its parent-chain protocol specifies.
- Calculate its SHA-256d hash.
- Decode the ZBTC child block's compact target using ZBTC's canonical compact-target decoder.
- Require the parent header hash to meet the ZBTC target.
- Reject malformed or non-canonical ZBTC target encodings and targets above the ZBTC proof-of-work limit.
- Enforce the selected strict chain-ID rule by rejecting a parent header whose encoded chain identifier equals ZBTC's identifier.

The parent header's own `nBits` field is not a substitute for the ZBTC target. The child target controls whether the parent hash is sufficient work for ZBTC. Parent-chain contextual difficulty validation is outside the child node's AuxPoW proof check.

## 7. Child block hash and version signaling

The child block hash must be calculated from the fixed 80-byte ZBTC block header only. The attached AuxPoW payload must not be included in the child header hash; otherwise the commitment would be circular.

A version bit or other canonical block-level discriminator is needed to distinguish ordinary ZBTC PoW from AuxPoW blocks and to prevent proof stripping or ambiguous interpretation. The exact bit layout, chain-ID field, activation behavior, and interaction with future version signaling remain open. Namecoin's bit assignments must not be copied without a ZBTC-specific allocation review.

For any block, validation must select exactly one proof mode:
- Ordinary PoW: the ZBTC header hash itself must meet the ZBTC target.
- AuxPoW: the attached parent header hash must meet the ZBTC target and the entire AuxPoW commitment must validate.

A block must not be accepted by silently falling back from a malformed AuxPoW proof to ordinary PoW.

## 8. Resource limits and rejection cases

Before implementation, the consensus specification must set explicit maxima for:
- Parent coinbase transaction serialized size.
- Parent coinbase input script length.
- Parent coinbase input/output counts.
- Parent coinbase Merkle branch depth.
- Auxiliary-chain Merkle branch depth.
- Total AuxPoW serialized size.

All counts and lengths must be checked before multiplication, addition, allocation, or shifting. Parsing must be bounded and transactional: a failed proof must not mutate chain state.

Negative tests must cover malformed coinbase transactions, witness/txid confusion, invalid parent Merkle branches, invalid auxiliary branches, mutated or duplicate commitments, wrong tree sizes, wrong chain slots, wrong chain IDs, incorrect parent header hashes, target boundaries, truncated payloads, oversized lengths, and integer-overflow attempts.

## 9. Consensus parameters still open

The following are deliberately not finalized:
- ZBTC chain identifier.
- Commitment marker and exact coinbase commitment encoding.
- Block version signaling and AuxPoW activation height.
- Parent chain(s) allowed and their header-format profiles.
- Branch depth and total proof size limits.
- Whether ordinary SHA-256d solo mining remains permanently enabled.
- Parent header timestamp acceptance rules.
- Mainnet, testnet, and regtest behavior.

The previously discussed `0x5A42` chain identifier and `fa be 6d 6d` marker remain candidates only. No genesis or consensus code may rely on them until formally selected and covered by test vectors.

## 10. Implementation sequence

1. Freeze the ZBTC hash byte-order contract and create byte-order test vectors.
2. Implement and fuzz a bounded parent coinbase parser with SegWit-aware txid calculation.
3. Implement generic Merkle-branch verification with explicit leaf index and maximum depth.
4. Implement strict commitment parsing and deterministic chain-slot validation.
5. Implement the parent-header PoW check against the child target.
6. Add complete positive and negative AuxPoW fixtures, including real Bitcoin parent headers and coinbase proofs.
7. Integrate the proof mode into block validation only after independent review and sanitizer/fuzz coverage.
8. Build a merged-mining template interface and pool/miner submission path after consensus validation is stable.

## References

- Namecoin Core, `src/auxpow.cpp` and `src/auxpow.h`:
  https://github.com/namecoin/namecoin-core/blob/master/src/auxpow.cpp
- Namecoin merged-mining overview:
  https://github.com/vinced/namecoin/blob/master/doc/README_merged-mining.md
- Namecoin FAQ on compatible SHA-256d parent chains:
  https://www.namecoin.org/docs/faq/

This draft uses Namecoin as a technical reference only. ZBTC remains an independent money chain and must define its own consensus constants, activation rules, serialization, and test vectors.
