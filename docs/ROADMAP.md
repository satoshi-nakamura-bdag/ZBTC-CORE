# ZBTC Development Roadmap

Work proceeds across independent tracks in parallel. Shared consensus formats and economic rules remain gated: parallel work must not invent incompatible wire formats, genesis outputs, signature rules, or monetary parameters.

A milestone is complete only when its implementation, tests, documentation, and required review are present.

## Current progress

| Track | Status | Implemented foundation | Remaining work |
| --- | --- | --- | --- |
| Requirements and protocol specifications | In progress | Project purpose, architecture, draft transaction/header/Merkle/ASERT/AuxPoW specifications | Freeze normative protocol versions and cross-module invariants |
| C17 foundation and serialization | Foundation present | Errors, checked arithmetic, bounded bytes/readers/writers, deterministic draft transaction encoding | Fuzzing, cross-platform verification, final consensus encoding |
| Cryptography | Foundation present | OpenSSL SHA-256d adapter; encrypted wallet-seed keystore using scrypt and AES-256-GCM | Reviewed signing/key derivation, transaction signature semantics, key-format agility |
| Transaction and ledger | In progress | Transaction primitives, in-memory UTXO accounting, canonical checksummed UTXO snapshot codec | Script authorization, block-atomic state transitions, durable storage, crash recovery and reorg handling |
| Block validation and chain state | In progress | 80-byte header codec, Merkle commitments/branches, transaction commitment checks, context-free header PoW check | Coinbase/subsidy/fee validation, contextual rules, chain index, fork choice, reorgs |
| SHA-256d mining | In progress | Hash adapter, compact target codec, target-limit and header-work checks, bounded CPU nonce scanner | Block-template construction, multithreading, mining interface/RPC, benchmarks, and pool/solo operation |
| ASERT | Draft implementation present | Integer calculation and upstream QA vectors | Freeze anchor/half-life/clamps, simulate proposed interval, independent consensus review |
| AuxPoW | Partial primitives present | Bitcoin coinbase parsing, Merkle path verification, parent-header target check, commitment and chain-slot helpers | Freeze parameters and attachment format; end-to-end block validation and merged-mining tests |
| Genesis and monetary issuance | Design gate | 21,000,000 ZBTC cap and 8 decimal places are project constraints | Final allocation outputs, emission curve, subsidy/rounding, genesis commitment and network IDs |
| P2P | In progress | Bounded versioned frame codec with payload checksum | Handshake, message registry, peer discovery/scoring, synchronization, DoS controls and reorg propagation |
| Wallet and payment | In progress | Encrypted 32-byte seed keystore | Key derivation, signing, addresses, transaction construction, backup/recovery, wallet UI, QR/NFC integration |
| Privacy | Research | Design direction documented | Protocol choice, audited proof system, wallet integration, threat model and performance testing |
| ZBTC-Q | Research | Post-quantum migration and crypto-agility direction documented | Hybrid key formats, standardized algorithms, interoperability, audits and migration plan |
| Public testnet | Not started | None | Genesis/test parameters, bootstrap nodes, monitoring, faucets, stress/fuzz/adversarial tests |
| Security review and Mainnet | Not started | CI with strict warnings and ASan/UBSan | Independent audit, remediation, reproducible releases, operational readiness and launch review |

## Parallel execution rules

1. Keep wallet, P2P, ledger/storage, consensus, and privacy work in separate reviewable changes where practical.
2. Shared formats are drafts until their specifications, vectors, and compatibility tests are approved.
3. Do not activate genesis, rewards, address prefixes, chain IDs, network magic, or AuxPoW parameters from unreviewed candidates.
4. Every new source, header, and test must be included in the CI source manifest.
5. Merge only after build, unit tests, AddressSanitizer, UndefinedBehaviorSanitizer, and scope review pass.

## Monetary and custody constraints

- Maximum supply: 21,000,000 ZBTC.
- Precision: 8 decimal places; 100,000,000 base units per ZBTC.
- Developer allocation: 1,100,000 ZBTC within the maximum supply.
- The developer allocation remains reserved in genesis until the wallet stage. From launch it has a 12-month lockup, followed by gradual release over the next 36 months. It must remain controlled by a wallet whose keys are generated and held exclusively by the developer.
- No genesis address or private key may be invented or hard-coded. The final spendable genesis output requires the approved genesis specification and a wallet-generated public key.

## Mainnet status

Mainnet is not ready. The repository contains tested building blocks, not a complete validating node, miner, wallet, or public network.
