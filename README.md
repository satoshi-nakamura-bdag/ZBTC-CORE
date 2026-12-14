# ZBTC — Independent Proof-of-Work Blockchain

**Ticker:** ZBTC  
**Tagline:** Power to the Network. Opportunity for Everyone.  
**Implementation language:** C17  
**Project type:** Independent Layer 1 Proof-of-Work blockchain

## Project overview

ZBTC is an independent blockchain being designed and implemented from the ground up in C17. It is intended to be its own Layer 1 network, with a native asset, consensus rules, peer-to-peer network, full node, wallets, and genesis configuration. ZBTC is not an ERC-20 or BEP-20 token.

The project takes inspiration from Bitcoin's principles: decentralized participation, proof of work, independently verifiable rules, peer-to-peer operation, predictable monetary policy, and user control of private keys. Its proposed extensions include Bitcoin merged mining, optional shielded transactions inspired by Zcash, and a long-term post-quantum cryptography initiative named **ZBTC-Q**.

This repository is the independent C implementation. The former Bitcoin Knots fork is not the code foundation of this project; prior material may be consulted only as research or reference where appropriate.

## Project status

**Early foundation / specification stage. Not mainnet-ready.**

The initial repository bootstrap contains a minimal C17 build, basic byte-view utilities, a small test, and CI configuration. It is not yet a functioning blockchain node. Consensus, mining, transaction processing, ledger state, networking, wallets, privacy, and post-quantum components must be implemented and independently tested before any public mainnet launch.

All parameters identified as targets or candidates below remain subject to formal specification, simulation, review, and testnet validation.

## Design goals

- Independent, modular C17 implementation; no C++ consensus core.
- Deterministic consensus-critical behavior and independently verifiable state.
- Conservative engineering, explicit specifications, and reproducible builds.
- Audited cryptographic libraries instead of custom cryptographic primitives.
- Clear separation between consensus code and optional applications or services.
- Public testnet, extensive adversarial testing, and security review before mainnet.

## Proposed core technology

| Area | Direction |
|---|---|
| Language | C17 |
| Consensus | Proof of Work |
| PoW hash | SHA-256d |
| Bitcoin merged mining | AuxPoW |
| Difficulty adjustment | ASERT |
| Target block interval | 1 second, subject to simulation and validation |
| Native asset | ZBTC |
| Ledger model | UTXO-oriented design |
| Network | Independent peer-to-peer network |

Merged mining must not make ZBTC dependent on Bitcoin for its monetary policy, difficulty rules, transaction validity, or chain state. ZBTC must validate its own AuxPoW proofs and maintain its own consensus parameters.

A one-second target is an engineering target, not a claim of instant finality or guaranteed one-second settlement. Propagation, stale blocks, reorganization behavior, security margins, and network performance must be measured before activation.

## Monetary policy

The planned maximum supply is **21,000,000 ZBTC**, with eight decimal places and 100,000,000 base units per ZBTC.

A planned **1,100,000 ZBTC developer allocation** is included within—not added to—the 21 million maximum. The intention is to place this allocation in a dedicated wallet whose private keys are created and controlled by the developer. No private keys or fabricated wallet addresses belong in this repository.

The broad issuance-duration target discussed for the project is 60 years. The exact initial reward, emission curve, halving or other reduction schedule, rounding behavior, unspendable remainder handling, and genesis allocation mechanism are not yet finalized. They must be mathematically reconciled with the maximum supply and covered by consensus tests before activation.

## Mining and consensus

Planned components:

- SHA-256d proof-of-work calculation and validation.
- Bitcoin AuxPoW merged-mining proof validation.
- ZBTC-specific difficulty and reward rules.
- ASERT difficulty adjustment with fully specified anchor and integer arithmetic.
- Block/header validation and chain selection.
- Reorganization handling and protection against malformed or invalid proofs.
- Optional solo-mining policy, which remains to be decided.

AuxPoW chain identifiers, commitment encoding, proof-tree rules, parent coinbase validation, target checks, and timestamp constraints require a formal specification and collision/replay analysis before they are frozen.

## Privacy — transparent and shielded transactions

The intended design supports transparent transactions and optional shielded transactions. The privacy direction is inspired by Zcash research and systems; it is not a claim that ZBTC already implements Zcash functionality.

Research and engineering areas include:

- Shielded notes and commitments.
- Nullifiers and double-spend prevention.
- Zero-knowledge proof generation and verification.
- Encrypted note data and wallet scanning.
- Viewing keys and recovery workflows.
- Transparent/shielded value flows and fee handling.
- Proof-system assumptions, performance, and auditability.

The proof system and cryptographic dependencies must be selected through security review. No cryptographic scheme will be improvised for production use.

## ZBTC-Q — post-quantum roadmap

ZBTC-Q is the project's planned cryptographic-agility and post-quantum migration initiative. It is a roadmap, not a statement that the current bootstrap or network is quantum-resistant.

Research candidates include:

- **ML-DSA (FIPS 204)** and **SLH-DSA (FIPS 205)** for digital signatures.
- **ML-KEM (FIPS 203)** for key establishment where applicable; ML-KEM is not a transaction-signature algorithm.
- Versioned key, address, and transaction formats.
- Hybrid classical/post-quantum migration paths.
- Wallet compatibility, key rotation, backup, and recovery.
- Review of privacy-proof and note-encryption assumptions under quantum threat models.

Algorithm selection, parameter sets, hybrid construction, and activation rules require independent cryptographic analysis.

## Planned software

- Full node.
- Independent ZBTC wallet.
- Command-line wallet and node tools.
- RPC interface.
- Block explorer.
- Mining software and merged-mining integration.
- Android wallet support as a later ecosystem milestone.

These are planned components; they are not represented as implemented in the current bootstrap.

## Development roadmap

1. Consolidate requirements and freeze versioned protocol specifications.
2. Strengthen C17 foundation, error handling, byte utilities, and test infrastructure.
3. Implement canonical serialization and audited cryptographic adapters.
4. Implement transaction primitives and UTXO state.
5. Implement block/header validation and chain-state management.
6. Implement SHA-256d proof of work and test vectors.
7. Specify, simulate, and implement ASERT.
8. Specify and implement AuxPoW validation and merged-mining tests.
9. Finalize genesis, network identifiers, address formats, and monetary issuance.
10. Implement peer-to-peer networking, synchronization, and reorganization handling.
11. Implement wallet, RPC, CLI, and explorer interfaces.
12. Research and integrate an audited shielded-transaction proof system.
13. Develop and test ZBTC-Q migration architecture.
14. Launch public testnet and conduct stress, fuzz, and adversarial testing.
15. Complete independent security review and mainnet-readiness assessment.

## Security and contribution principles

- Use checked arithmetic and bounded parsing.
- Treat all network input as untrusted.
- Keep consensus behavior deterministic across supported platforms.
- Maintain unit, integration, regression, and fuzz tests.
- Use AddressSanitizer and UndefinedBehaviorSanitizer where supported.
- Review dependencies, build provenance, and release artifacts.
- Do not describe a feature as complete until implementation and tests demonstrate it.
- Do not launch mainnet before protocol review, testnet operation, and security assessment.

## Project identity

**Name:** ZBTC  
**Ticker:** ZBTC  
**Tagline:** Power to the Network. Opportunity for Everyone.  
**Author:** ROUAISSI AYMEN
