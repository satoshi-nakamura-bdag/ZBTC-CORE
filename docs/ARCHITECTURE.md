# ZBTC Architecture

## Status

This document describes the intended architecture. It is not evidence that the listed modules are implemented.

## Architectural boundaries

ZBTC is an independent C17 Layer 1 blockchain. The consensus core must not depend on user-interface code, explorer services, external business services, or application-layer AI services.

## Planned modules

- **base:** fixed-width types, errors, checked arithmetic, byte buffers, and bounded readers/writers.
- **crypto:** adapters to reviewed cryptographic libraries; no home-grown production primitives.
- **serialization:** canonical, versioned encodings with strict size limits.
- **transaction:** transaction parsing, identifiers, signatures, and validation.
- **ledger:** UTXO state, spend tracking, and deterministic state transitions.
- **block:** headers, blocks, merkle commitments, and contextual validation.
- **pow:** SHA-256d work calculation and target checks.
- **difficulty:** ASERT calculation with a specified anchor and consensus-safe integer arithmetic.
- **auxpow:** parent-chain proof and merged-mining commitment validation.
- **chain:** chain selection, reorganization, and persistent chain state.
- **p2p:** peer discovery, message framing, synchronization, and peer limits.
- **wallet:** key management, transaction construction, backup, and recovery.
- **rpc-cli:** local node control and application interfaces.
- **privacy:** separately reviewed shielded transaction and wallet components.
- **zbtc-q:** cryptographic agility and post-quantum migration support.

## Consensus boundary

Every consensus decision must be deterministic and reproducible from protocol inputs. Network messages and stored data are untrusted and must be parsed with explicit bounds. Consensus code must not rely on wall-clock ordering, locale, floating-point arithmetic, or undefined behavior.

## Storage and recovery

Persistent formats must be versioned, checksummed where appropriate, bounded, and recoverable after interrupted writes. Database or storage-engine selection remains open until requirements and failure testing are complete.

## Platform strategy

The initial implementation targets portable C17. Build and test coverage should include Linux and Android/Termux where practical. Platform-specific wallet interfaces must remain outside the consensus core.
