# ZBTC Public Testnet Release Gate

## Release status

**Status: BLOCKED — no public Testnet release is authorized yet.**

This document defines the minimum evidence required before publishing a public ZBTC Testnet release. The current repository contains tested component-level primitives, not a complete validating node or operational network. A documentation milestone is not a network release.

Do not create a public release tag, publish binaries as a runnable node, advertise a live network, or invite users to send value until every mandatory gate below is satisfied.

## Mandatory release gates

### 1. Consensus and monetary rules
- [ ] Publish versioned normative specifications for block, transaction, script, witness, coinbase, and chain-validation rules.
- [ ] Freeze Testnet-specific network magic, P2P/RPC ports, address and key formats, genesis header, genesis transaction/state, and seed-node policy.
- [ ] Freeze and test the Testnet proof-of-work limit, compact-target rules, ASERT anchor/half-life/clamps, timestamp rules, and activation behavior.
- [ ] Complete end-to-end AuxPoW attachment validation, including commitment placement, chain ID, Merkle branches, parent coinbase proof, parent header work, and replay protection; or explicitly disable AuxPoW on Testnet in a normative configuration.
- [ ] Implement and validate coinbase reward, fees, maturity, supply accounting, and all monetary boundary conditions.
- [ ] Publish deterministic positive, negative, boundary, and cross-platform consensus vectors.

### 2. Full node and chain state
- [ ] Implement complete contextual block and transaction validation, including script/signature authorization.
- [ ] Implement atomic block connection/disconnection, durable chain and UTXO storage, crash recovery, fork choice, and reorganization handling.
- [ ] Implement P2P handshake, peer management, message registry, synchronization, peer limits, and denial-of-service protections.
- [ ] Demonstrate independent nodes can bootstrap, synchronize, restart, and recover the same chain state.

### 3. Mining and operations
- [ ] Implement block-template construction, coinbase creation, mining work distribution/submission, and reward validation.
- [ ] Demonstrate sustained Testnet mining and recovery from stale blocks and node restarts.
- [ ] Prepare monitored seed nodes, public endpoints, status/health checks, logs, backups, and an incident-response procedure.
- [ ] Publish an operator guide and a reproducible node build procedure.

### 4. Wallet and user safety
- [ ] Implement wallet creation and recovery using a reviewed derivation and address standard.
- [ ] Complete secure key storage on Android and iOS; verify backup, restore, and device-loss procedures.
- [ ] Implement address display, QR receive requests, transaction construction, fee display, signing, broadcast, and confirmed/unconfirmed history.
- [ ] Clearly label all Testnet balances and assets as having no monetary value.
- [ ] Do not distribute a wallet build that can sign or broadcast transactions until it is connected only to the intended Testnet and network separation is tested.

### 5. Quality and security
- [ ] CI passes strict C17 builds, unit/integration tests, ASan, and UBSan.
- [ ] Add fuzzing for untrusted network, serialization, transaction, block, and consensus parsers.
- [ ] Complete multi-node integration tests, long-running stability tests, adversarial/reorg tests, and cross-platform determinism checks.
- [ ] Review dependencies, release provenance, configuration defaults, and network isolation.
- [ ] Resolve all critical/high-severity findings from an independent review; publish known limitations.

## Release package

Only after all mandatory gates pass, prepare:
- Versioned source tag and signed release notes.
- Reproducible node binaries for supported platforms, with SHA-256 checksums and build provenance.
- Testnet configuration, genesis identifiers, seed-node list, ports, and operator instructions.
- Wallet builds only after the wallet-specific gates pass.
- Faucet policy, explorer/status links, bug-report process, and explicit Testnet/no-value warning.

Suggested tag convention: `v0.x.y-testnet.N`. The exact version is assigned only when a real candidate is validated. This convention does not authorize creating a tag now.

## Mainnet is a separate release

A successful Testnet release does not imply Mainnet readiness. Mainnet requires a separate frozen consensus/economic specification, independent security audit and remediation, sustained Testnet operation, reproducible release artifacts, genesis verification, operational readiness, and an explicit launch review.

## Current implementation snapshot

The repository currently has component-level C17 foundations for hashing, block headers, compact targets, Merkle commitments, ASERT calculation, partial Bitcoin coinbase/AuxPoW helpers, transaction/UTXO primitives, P2P frame encoding, wallet keystore/signing primitives, and a UTXO snapshot codec.

These components do not yet constitute a complete validating node, mining service, P2P network, or usable wallet. The Android/iOS pull request currently supplies UI/project foundations only; wallet creation, recovery, key management integration, QR, signing, networking, and functional send/receive are not implemented.

**Current decision: continue engineering and testing. Do not publish a Testnet release yet.**
