# ZBTC Parallel Engineering Workstreams

Status: active engineering coordination document. This document does not claim that any unfinished component is implemented.

## Operating model

Engineering proceeds across independent workstreams in parallel. Each workstream owns its specifications, implementation, tests, and review. Shared protocol interfaces are versioned before integration. A component is complete only when its implementation, negative tests, sanitizer coverage, and integration behavior pass on the main branch.

No workstream may silently freeze a consensus parameter or introduce a production cryptographic construction. Changes that affect transaction validity, block validity, monetary issuance, addresses, or wire compatibility require an explicit versioned specification and test vectors.

## Workstream A — Core node and ledger

**Current foundation:** C17 build, transaction serialization/identifier primitives, UTXO value-accounting prototype, UTXO snapshot codec, block header and context-free block checks.

**Implementation tasks**
1. Define canonical transaction and block decoding with strict bounds and canonical encodings.
2. Implement transaction authorization and script/locking-condition validation; signing primitives alone are not transaction validation.
3. Add a transactional ledger transition API: validate all inputs, outputs, fees, coinbase rules and state changes before committing any mutation.
4. Persist chain metadata and UTXO state with crash-safe writes and deterministic recovery.
5. Add atomic disconnect/connect operations for reorganizations.

**Exit gate:** deterministic valid/invalid transaction and block vectors; no partial state mutation on failure; restart/recovery tests; reorg round-trip tests; fuzzing of parsers.

## Workstream B — Consensus, difficulty and monetary policy

**Current foundation:** SHA-256d, header PoW primitive, compact-target conversion, ASERT arithmetic and imported QA vectors, Merkle checks, AuxPoW parsing/verification primitives, context-free block PoW and transaction-commitment check.

**Implementation tasks**
1. Freeze the genesis parameters, network PoW limit, ASERT anchor/half-life/clamps and timestamp rules.
2. Complete contextual header validation against parent-chain history.
3. Complete AuxPoW validation and define replay-resistant chain ID and commitment rules before activation.
4. Specify and implement fork choice, stale-block handling and bounded reorganization policy.
5. Finalize subsidy, fee, coinbase maturity, rounding and issuance accounting so the 21,000,000 ZBTC cap is mathematically enforced.
6. Add block validation as one state-transition operation, not a collection of independent checks.

**Exit gate:** normative specification, positive/negative/boundary vectors, cross-platform deterministic results, long-run emission simulation and reorg tests. The one-second target remains a target until propagation and reorg simulations justify it.

## Workstream C — P2P networking and synchronization

**Current foundation:** bounded version-1 frame encoder/decoder with payload checksum. It is a framing primitive, not a peer network.

**Implementation tasks**
1. Specify versioned handshake and synchronization message schemas: version, verack, ping, pong, getheaders, headers, getdata, block, tx and reject.
2. Implement a bounded handshake state machine with protocol-version negotiation and network identity checks.
3. Add nonblocking peer I/O, connection limits, read/write deadlines and per-peer message/byte rate limits.
4. Implement peer discovery and address gossip only after network identifiers, ports and seed policy are approved.
5. Implement header-first synchronization, block download scheduling, duplicate suppression and chain-work comparison.
6. Add peer scoring and safe disconnect behavior; never trust peer-provided data without local consensus validation.

**Exit gate:** at least three independent local nodes can connect, handshake, synchronize the same test chain, relay transactions/blocks, reject malformed messages and recover from peer disconnects.

## Workstream D — Mining and merged mining

**Current foundation:** bounded CPU nonce scanner and SHA-256d/PoW checks. This is not yet a complete block-template or mining service.

**Implementation tasks**
1. Build a node-owned block-template API that selects valid transactions and constructs the coinbase and Merkle commitment.
2. Connect the CPU miner to templates and submit candidate blocks through the same full validation path used by peers.
3. Implement ZBTC job lifecycle, stale-work rejection, nonce/extranonce handling and measurable hash-rate reporting.
4. Complete AuxPoW template/commitment integration and a test harness that proves one parent-work result can be checked independently by ZBTC nodes.
5. Define pool-facing RPC/Stratum compatibility only after the AuxPoW wire format is frozen.

**Exit gate:** reproducible regtest mining, accepted and rejected block tests, stale-job tests, and a multi-node merged-mining demonstration. No claim of compatibility with public Bitcoin pools until tested with an actual integration.

## Workstream E — Wallets and key security

**Current foundation:** Ed25519 signing and encrypted keystore primitives; Android/iOS UI foundations are separate from a functional wallet.

**Implementation tasks**
1. Finalize transaction signature hashing, key derivation, address encoding and network separation before wallet funds are supported.
2. Implement secure random seed generation, encrypted backup/recovery and explicit passphrase handling.
3. Integrate platform secure storage (Android Keystore and iOS Keychain/Secure Enclave where appropriate).
4. Implement transaction construction, fee estimation, signing, verification and broadcast through a node RPC interface.
5. Add receive addresses, QR encode/decode, balance/history, confirmation tracking and safe error states.
6. Keep developer allocation keys entirely user-controlled. Never commit, upload, log or transmit private keys or seed phrases. The 1,100,000 ZBTC allocation is included within the 21,000,000 cap and remains reserved in genesis until the wallet stage, then follows a 12-month lockup from launch and gradual release over the following 36 months. Its wallet must use keys generated and controlled exclusively by the developer.

**Exit gate:** independent key-generation/recovery tests, signing vectors, encrypted-backup tests, platform security review and end-to-end send/receive on a private test network. A UI preview is not a wallet release.

## Workstream F — Privacy

**Current foundation:** research and roadmap documentation only.

**Implementation tasks**
1. Compare mature shielded-payment designs and maintained proof-system libraries; do not invent cryptographic primitives.
2. Specify note commitments, nullifiers, proof statements, encrypted note payloads, viewing keys and recovery.
3. Define transparent/shielded value flow, fees, wallet scanning and denial-of-service limits.
4. Prototype proof verification and wallet proving performance separately from consensus activation.
5. Obtain independent cryptographic review and publish reproducible test vectors.

**Exit gate:** reviewed protocol specification, audited dependencies, interoperability vectors, wallet recovery tests and measured mobile proving/verification costs. Optional shielded payments remain disabled until all gates pass.

## Workstream G — ZBTC-Q post-quantum readiness

**Current foundation:** research roadmap only; the current network is not post-quantum resistant.

**Implementation tasks**
1. Inventory every cryptographic use: ownership signatures, key establishment, transport, encrypted wallet backups and privacy-proof assumptions.
2. Evaluate ML-DSA (FIPS 204) and SLH-DSA (FIPS 205) as signature candidates; evaluate ML-KEM (FIPS 203) for key establishment only, not transaction signatures.
3. Design versioned key/address/transaction identifiers and algorithm agility with downgrade protection.
4. Prototype hybrid classical/post-quantum wallet authorization and migration/recovery flows using vetted libraries.
5. Measure signature size, transaction size, verification cost and mobile storage/network impact.

**Exit gate:** independent cryptographic review, published parameter sets and vectors, downgrade/replay tests, wallet interoperability and an explicit network activation proposal. Do not label ZBTC quantum-resistant before activation and review.

## Workstream H — Testnet, QA and release engineering

**Current foundation:** C17 CI and GitHub Pages deployment; a release-readiness document is not a running network.

**Implementation tasks**
1. Maintain CI for normal builds, unit tests, ASan/UBSan, fuzz smoke tests and supported compiler/platform matrix.
2. Add deterministic regtest fixtures and multi-process node integration tests.
3. Produce reproducible node, CLI and wallet builds with checksums and software bill of materials.
4. Launch a private multi-node test network only after genesis and consensus parameters are frozen.
5. Publish a public Testnet only after peer sync, mining, wallet send/receive, reorg, restart, abuse and recovery gates pass.
6. Keep Testnet and Mainnet genesis, network magic, ports, address prefixes and keys strictly separated.

**Exit gate:** documented release candidate, reproducible artifacts, independent node synchronization, no known critical consensus/security failures, and a published incident/reset procedure.

## Shared integration order

Workstreams A–H progress concurrently. Integration dependencies are enforced at their interfaces:

- A + B define the single authoritative state-transition and block-validation API.
- C consumes that API for every received block and transaction.
- D obtains templates from A/B and submits candidates through the same API.
- E uses the finalized transaction/address/signature interfaces and communicates through C's node RPC.
- F and G remain separately versioned research/implementation tracks until reviewed activation proposals exist.
- H continuously tests all tracks and controls the Testnet release gate.

## Current release truth

ZBTC is an early engineering project, not a running public Testnet or Mainnet. Existing primitives and documentation must not be described as a complete validating node, production wallet, active merged-mining network, deployed shielded-payment system, or post-quantum-resistant currency. Progress is measured by integrated builds, passing tests, reproducible multi-node behavior and release artifacts.
