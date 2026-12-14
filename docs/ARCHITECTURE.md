# ZBTC Architecture

## Status

This document describes the intended architecture. It is not evidence that the listed modules are implemented.

## Purpose and boundary

ZBTC is an independent peer-to-peer electronic cash system. Its sole purpose is money: enabling users to hold, transfer, and verify value directly without a centralized payment intermediary.

The architecture is an independent C17 Layer 1 blockchain. Every component must serve the issuance, ownership, transfer, privacy, security, or independent verification of ZBTC. ZBTC is not designed as a general-purpose application platform or a host for unrelated services.

The consensus core must not depend on user-interface code or external services.

## Planned modules

- **base:** fixed-width types, errors, checked arithmetic, byte buffers, and bounded readers/writers.
- **crypto:** adapters to reviewed cryptographic libraries; no home-grown production primitives.
- **serialization:** canonical, versioned encodings with strict size limits.
- **transaction:** payment parsing, identifiers, signatures, and validation.
- **ledger:** UTXO state, spend tracking, and deterministic monetary state transitions.
- **block:** headers, blocks, merkle commitments, and contextual validation.
- **pow:** SHA-256d work calculation and target checks.
- **difficulty:** ASERT calculation with a specified anchor and consensus-safe integer arithmetic.
- **auxpow:** parent-chain proof and merged-mining commitment validation.
- **chain:** chain selection, reorganization, and persistent chain state.
- **p2p:** peer discovery, message framing, synchronization, and peer limits.
- **wallet:** self-custody, payment construction, backup, and recovery.
- **privacy:** separately reviewed shielded-payment and wallet components.
- **zbtc-q:** cryptographic agility and post-quantum migration support.

Node control interfaces, command-line tools, and block-explorer views are supporting interfaces for operating and independently verifying the money network. They are not separate platform objectives.

## Consensus boundary

Every consensus decision must be deterministic and reproducible from protocol inputs. Network messages and stored data are untrusted and must be parsed with explicit bounds. Consensus code must not rely on wall-clock ordering, locale, floating-point arithmetic, or undefined behavior.

## Storage and recovery

Persistent formats must be versioned, checksummed where appropriate, bounded, and recoverable after interrupted writes. Database or storage-engine selection remains open until requirements and failure testing are complete.

## Platform strategy

The initial implementation targets portable C17. Build and test coverage should include Linux and Android/Termux where practical. Platform-specific wallet interfaces must remain outside the consensus core.
