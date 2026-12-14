# ZBTC Testnet and Wallet Completion Plan

**Status:** Active execution plan. No item below is complete merely because it is listed.
**Repository:** ZBTC-CORE
**Network model:** Independent peer-to-peer network. No centralized wallet API, balance server, or RPC dependency.

## Non-negotiable architecture

- ZBTC remains an independent Proof-of-Work Layer 1.
- Full nodes validate consensus and exchange blocks and transactions directly with other peers.
- Native clients use the ZBTC P2P transport directly over TCP.
- Browser clients use authenticated, encrypted WebSocket connections directly to participating ZBTC peers. A WebSocket endpoint is a peer transport, not a centralized wallet gateway; peers must speak the same versioned P2P protocol and must not hold wallet secrets.
- Peer discovery may use multiple independently operated bootstrap peers and/or DNS seeds only to find peers. Discovery infrastructure must not be trusted for balances, transaction validity, chain selection, or consensus.
- Wallets independently verify headers, proof of work, chain selection, transaction inclusion, and proofs. A peer response is never accepted as consensus truth without local verification.
- No private key, mnemonic, seed, or backup passphrase is sent to any peer.
- Health-only HTTP/RPC is not the wallet connectivity architecture and must not be presented as a working network connection.

## Stage A — Freeze the Testnet protocol

- [ ] Freeze network magic, protocol version, message registry, serialization, size limits, and compatibility rules.
- [ ] Freeze genesis block, chain identifier, initial difficulty, proof-of-work limit, and retarget parameters.
- [ ] Specify the exact SHA-256d block-header preimage and canonical block serialization.
- [ ] Specify AuxPoW activation and validation rules, or explicitly disable AuxPoW on the first testnet until its full validation is complete.
- [ ] Specify subsidy, fees, integer rounding, coinbase maturity, and supply conservation.
- [ ] Specify transaction format, input authorization, signature preimage/domain separation, and script/locking rules.
- [ ] Add deterministic genesis, transaction, block, difficulty, and rejection test vectors.

**Gate:** independent implementations produce identical hashes and accept/reject the same consensus vectors.

## Stage B — Complete the validating node and local testnet

- [ ] Implement transaction contextual validation and atomic UTXO state transitions.
- [ ] Implement block validation, proof-of-work checks, difficulty adjustment, subsidy and fee accounting.
- [ ] Implement persistent chain/UTXO state, crash-safe commits, recovery, and reorganization handling.
- [ ] Implement mempool policy separately from consensus validity.
- [ ] Implement node lifecycle, configuration, data directory, logging, and graceful shutdown.
- [ ] Implement two or more independently running local nodes and verify peer-to-peer block and transaction propagation.
- [ ] Test invalid blocks, invalid signatures, double spends, stale blocks, reorgs, restart recovery, and database corruption.

**Gate:** a reproducible multi-node local testnet mines and validates blocks without a trusted coordinator.

## Stage C — Complete direct P2P networking

- [ ] Extend framing and handshake with network identity, protocol negotiation, nonces, and capability negotiation.
- [ ] Add authenticated/encrypted peer transport with a reviewed standard construction; checksums alone are not peer authentication.
- [ ] Add peer address records, multiple bootstrap sources, peer discovery, bans, connection limits, rate limits, and peer scoring.
- [ ] Add ping/pong, inventory, transaction relay, block relay, header-first synchronization, bounded getdata, and compact/recovery behavior.
- [ ] Add timeout, duplicate-peer, eclipse-resistance, malformed-message, and denial-of-service tests.
- [ ] Add browser-compatible WSS transport on participating peers, carrying the same versioned P2P messages; do not add a centralized wallet API.
- [ ] Verify native TCP peers and browser WSS peers interoperate at the protocol-message level.

**Gate:** nodes discover multiple peers, synchronize, relay valid transactions/blocks, and recover safely when peers disappear.

## Stage D — Public Testnet operations

- [ ] Publish reproducible node builds and configuration for independent operators.
- [ ] Publish multiple bootstrap peer records operated independently; no single endpoint is required for consensus or wallet correctness.
- [ ] Launch testnet with a documented genesis and network parameters.
- [ ] Exercise sustained mining, peer churn, partitions, reorgs, restart/recovery, and adversarial traffic.
- [ ] Publish test vectors, testnet explorer data sources, known limitations, and incident/recovery procedures.
- [ ] Keep testnet coins explicitly valueless and separate from any mainnet key/address assumptions.

**Gate:** public multi-operator testnet remains synchronized under realistic churn and passes regression/security testing.

## Stage E — Wallet protocol and recovery specification

- [ ] Select and vendor a pinned, reviewed BIP39 implementation and official wordlist with provenance and checksum.
- [ ] Implement 12- and 24-word mnemonic generation with entropy and checksum validation.
- [ ] Specify BIP39 seed conversion and a reviewed SLIP-0010 Ed25519 derivation design.
- [ ] Assign and document ZBTC coin type / derivation path before freezing addresses; do not invent a mainnet path.
- [ ] Specify versioned ZBTC address encoding, network prefix, checksum, and key-type identifiers.
- [ ] Specify encrypted backup format, migration, recovery, key rotation, and secure memory handling.
- [ ] Keep mnemonic display local and one-time; never log it, store it in browser localStorage, or transmit it.
- [ ] Keep the backup-encryption passphrase distinct from the BIP39 mnemonic and optional BIP39 passphrase in the UI.

**Gate:** cross-implementation known-answer vectors prove mnemonic, seed, derived keys, addresses, and recovery match exactly.

## Stage F — Complete wallet functionality

- [ ] Create wallet and display verified recovery phrase with a confirmation challenge.
- [ ] Restore from recovery phrase and from encrypted backup.
- [ ] Generate and validate ZBTC testnet addresses.
- [ ] Connect directly to multiple P2P peers using native TCP or browser WSS peer transport.
- [ ] Synchronize and independently verify headers and relevant transaction proofs.
- [ ] Scan wallet transactions and calculate confirmed/unconfirmed balances locally.
- [ ] Construct, sign, fee-check, and broadcast transactions directly to peers.
- [ ] Track confirmations, replacements/conflicts, reorgs, and transaction status.
- [ ] Add receive QR, send flow, address book, history, network/peer diagnostics, and clear error states.
- [ ] Add lock, session timeout, encrypted backup export/import, and secret-clearing behavior.
- [ ] Add browser and Android device tests, including offline, peer loss, wrong network, invalid proof, and recovery cases.

**Gate:** end-to-end testnet send/receive succeeds between independently controlled wallets and independently operated nodes, including restore and reorg scenarios.

## Stage G — Privacy and ZBTC-Q integration

- [ ] Keep transparent testnet transactions as the baseline until privacy protocol selection is reviewed.
- [ ] Select an established shielded-payment proof system; specify notes, commitments, nullifiers, encrypted memo, viewing/recovery keys, and value conservation.
- [ ] Benchmark proving and verification on supported Android hardware before enabling wallet UI.
- [ ] Specify cryptographic agility and post-quantum key/address/signature versioning.
- [ ] Evaluate FIPS-standardized post-quantum signature candidates and hybrid migration with independent cryptographic review.
- [ ] Do not label any release quantum-resistant until the selected construction is implemented, tested, and reviewed.

**Gate:** privacy and post-quantum features pass protocol review, interoperability vectors, performance tests, and independent security assessment.

## Stage H — Release readiness

- [ ] Full unit, integration, multi-node, fuzz, sanitizer, property, and regression suites pass.
- [ ] Reproducible builds and dependency/provenance review pass.
- [ ] Independent consensus, P2P, wallet, privacy, and cryptographic security reviews are complete.
- [ ] Backup/restore, device loss, recovery, and migration drills pass.
- [ ] Mainnet genesis and monetary policy are frozen only after all preceding gates are approved.

## Current audited baseline (2026-12-14)

Implemented foundations include C17 utilities, SHA-256d helpers, draft block/PoW/Merkle and ASERT components, UTXO/snapshot primitives, P2P frame/TCP transport and a basic VERSION/VERACK state machine, native keystore/signing primitives, and a browser-local encrypted Ed25519 keypair backup.

Still missing for a working Testnet: finalized consensus parameters and genesis, complete transaction authorization and contextual validation, a running chain state machine, persistent chain/UTXO integration, node peer manager and message handlers, peer discovery, authenticated transport, synchronization/relay, and multi-node integration tests.

Still missing for a complete wallet: a standardized mnemonic and derivation/address specification, direct P2P client integration, local chain/transaction verification and scanning, balance calculation, transaction construction/signing/broadcast, confirmations/reorg handling, and end-to-end recovery tests.

The existing health endpoint is diagnostic only. It is not a blockchain node, peer connection, wallet API, or substitute for direct P2P.
