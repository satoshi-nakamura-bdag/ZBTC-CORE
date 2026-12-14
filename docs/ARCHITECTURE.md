# ZBTC Architecture

## Status

This document describes the intended architecture and distinguishes implemented foundations from incomplete modules. A listed module is not complete merely because its interface or draft implementation exists.

## Purpose and boundary

ZBTC is an independent peer-to-peer electronic cash system. Its sole purpose is money: enabling users to hold, transfer, and verify value directly without a centralized payment intermediary.

The architecture is an independent C17 Layer 1 blockchain. Every component must serve the issuance, ownership, transfer, privacy, security, or independent verification of ZBTC. ZBTC is not designed as a general-purpose application platform or a host for unrelated services.

The consensus core must not depend on user-interface code or external services.

## Modules and implementation status

- **base:** errors, checked arithmetic, byte buffers, and bounded readers/writers are implemented.
- **crypto:** OpenSSL SHA-256d adapter and encrypted wallet-seed keystore are implemented; signing/key derivation are not complete.
- **serialization:** canonical bounded primitives and draft transaction serialization are implemented; final consensus encoding remains open.
- **transaction:** draft transaction parsing, identifiers, and value bounds are implemented; signatures and script validation are not.
- **ledger:** in-memory UTXO accounting and a checksummed canonical snapshot codec are implemented; durable storage, atomic block application, and reorg recovery are not.
- **block:** header codec, Merkle commitments/branches, transaction commitment checks, and a context-free PoW check are implemented; contextual block validation is not.
- **pow:** SHA-256d target checking and a bounded synchronous CPU nonce scanner are implemented; block-template construction and the full mining lifecycle are not.
- **difficulty:** ASERT calculation and QA vectors exist; consensus parameters and network simulation are pending.
- **auxpow:** coinbase parsing and proof/commitment primitives exist; end-to-end block attachment validation and frozen parameters are pending.
- **chain:** an in-memory connected-header index now records parent links, heights, timestamps, compact targets, and competing branches; consensus validation, cumulative-work fork choice, active-chain selection, reorganization, and persistent chain state are not implemented.
- **p2p:** bounded transport frame encoding/decoding and a VERSION/VERACK handshake state machine are implemented; socket lifecycle integration, message dispatch, peer discovery, synchronization, encryption/authentication and DoS controls are not.
- **wallet:** encrypted seed storage is implemented; key derivation, signing, address formats, transaction construction, backup/recovery, and user interfaces are not.
- **privacy:** shielded-payment design research only; no production shielded transaction implementation.
- **zbtc-q:** cryptographic-agility and post-quantum migration research only; no claim of current quantum resistance.

Node control interfaces, command-line tools, and block-explorer views are supporting interfaces for operating and independently verifying the money network. They are not separate platform objectives.

## Consensus boundary

Every consensus decision must be deterministic and reproducible from protocol inputs. Network messages and stored data are untrusted and must be parsed with explicit bounds. Consensus code must not rely on wall-clock ordering, locale, floating-point arithmetic, or undefined behavior.

## Storage and recovery

Persistent formats must be versioned, checksummed where appropriate, bounded, and recoverable after interrupted writes. The connected-header index and UTXO snapshot codec are in-memory/serialization foundations; neither is a complete durable database or crash-recovery system. Database or storage-engine selection remains open until requirements and failure testing are complete.

## Platform strategy

The initial implementation targets portable C17. Build and test coverage should include Linux and Android/Termux where practical. Platform-specific wallet interfaces must remain outside the consensus core.
