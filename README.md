# ZBTC — Peer-to-Peer Electronic Cash System

<p align="center">
  <img src="assets/zb-logo.svg" alt="Official ZBTC logo" width="220" />
</p>

**Ticker:** ZBTC  
**Project identity:** Money  
**Implementation language:** C17  
**Protocol:** Independent Proof-of-Work Layer 1

## Project definition

**ZBTC is an independent peer-to-peer electronic cash system: digital money designed to let people hold and transfer value directly, without banks, payment processors, or other centralized financial intermediaries.**

Its purpose is singular: **Money.**

ZBTC is being built as an independent Proof-of-Work Layer 1 blockchain with its own native currency, monetary policy, consensus rules, transaction system, and peer-to-peer network. It is not an ERC-20 or BEP-20 token, and it is not a general-purpose application platform, computing marketplace, or collection of unrelated blockchain services.

The network's protocol, mining, privacy features, wallets, and supporting software exist to serve the use of ZBTC as money: issuance, ownership, transfer, verification, and protection of value.

This project is implemented independently from the ground up in C17. The former Bitcoin Knots fork is not its code foundation; earlier material may be consulted only as research or reference where appropriate.

## Monetary principles

- **Peer-to-peer electronic cash:** users can transfer ZBTC directly without a central payment intermediary.
- **Decentralized verification:** independent participants verify transactions and consensus rules.
- **Proof-of-work security:** mining contributes to the security of the monetary network and its issuance process.
- **Independent monetary policy:** supply and issuance are governed by explicit, verifiable protocol rules.
- **Scarcity:** the planned maximum supply is 21,000,000 ZBTC.
- **Financial privacy:** the design aims to support transparent and optional shielded payments.
- **Censorship resistance:** no central operator is intended to control access to valid transactions.
- **Self-custody:** users control their funds through their own wallet keys.
- **Long-term cryptographic agility:** ZBTC-Q is the planned path for evaluating and migrating to post-quantum cryptography.

## Project status

**Early engineering foundation. Not mainnet-ready.**

The repository currently contains a C17 build, byte and serialization utilities, draft transaction encoding/decoding and identifier hashing, a bounded in-memory UTXO value-accounting prototype, shared error codes, checked integer arithmetic, an OpenSSL-backed SHA-256d adapter, draft block-header and Merkle primitives, compact proof-of-work target conversion, a parameterized draft ASERT calculation, and unit tests. These are development primitives, not a functioning blockchain node. Transaction authorization, persistent ledger state, contextual block validation, difficulty adjustment, AuxPoW, chain selection, networking, wallets, privacy, and post-quantum components remain to be specified, implemented, and independently tested.

The current engineering baseline and release gates are documented in [Project Foundation](docs/SPECIFICATIONS/PROJECT_FOUNDATION.md).

All parameters identified as targets or candidates remain subject to formal specification, simulation, review, and testnet validation.

## Core protocol direction

| Area | Direction |
|---|---|
| Implementation | Portable C17 |
| Network purpose | Peer-to-peer electronic cash |
| Consensus | Proof of Work |
| PoW hash | SHA-256d |
| Merged mining | Bitcoin AuxPoW, subject to full specification |
| Difficulty adjustment | ASERT |
| Target block interval | 1 second, subject to simulation and validation |
| Native money | ZBTC |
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

## Payment privacy

The intended design supports transparent transactions and optional shielded transactions. The privacy direction is inspired by Zcash research and systems; it is not a claim that ZBTC already implements Zcash functionality.

Research and engineering areas include:

- Shielded notes and commitments.
- Nullifiers and double-spend prevention.
- Zero-knowledge proof generation and verification.
- Encrypted payment data and wallet scanning.
- Viewing keys and recovery workflows.
- Transparent/shielded value flows and fee handling.
- Proof-system assumptions, performance, and auditability.

The proof system and cryptographic dependencies must be selected through security review. No cryptographic scheme will be improvised for production use.

## ZBTC-Q — post-quantum roadmap

ZBTC-Q is the planned cryptographic-agility and post-quantum migration initiative for protecting ownership and transfer of money over the long term. It is a roadmap, not a statement that the current bootstrap or network is quantum-resistant.

Research candidates include:

- **ML-DSA (FIPS 204)** and **SLH-DSA (FIPS 205)** for digital signatures.
- **ML-KEM (FIPS 203)** for key establishment where applicable; ML-KEM is not a transaction-signature algorithm.
- Versioned key, address, and transaction formats.
- Hybrid classical/post-quantum migration paths.
- Wallet compatibility, key rotation, backup, and recovery.
- Review of privacy-proof and payment-encryption assumptions under quantum threat models.

Algorithm selection, parameter sets, hybrid construction, and activation rules require independent cryptographic analysis.

## Supporting software

The project may provide a full node, wallet, command-line tools, RPC interface, explorer, and mining software. These are supporting tools for using, securing, and verifying ZBTC as money; they are not separate product goals or general-purpose platform features.

These components are planned and are not represented as implemented in the current bootstrap.

## Development roadmap

1. Consolidate monetary requirements and freeze versioned protocol specifications.
2. Strengthen the C17 foundation, error handling, byte utilities, and test infrastructure.
3. Implement canonical serialization and audited cryptographic adapters.
4. Implement transaction primitives and UTXO state.
5. Implement block/header validation and chain-state management.
6. Implement SHA-256d proof of work and test vectors.
7. Specify, simulate, and implement ASERT.
8. Specify and implement AuxPoW validation and merged-mining tests.
9. Finalize genesis, network identifiers, address formats, and monetary issuance.
10. Implement peer-to-peer networking, synchronization, and reorganization handling.
11. Implement wallet, RPC, CLI, and explorer support for holding and transferring ZBTC.
12. Research and integrate an audited shielded-payment proof system.
13. Develop and test the ZBTC-Q migration architecture.
14. Launch public testnet and conduct stress, fuzz, and adversarial testing.
15. Complete independent security review and mainnet-readiness assessment.

## Security and engineering principles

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
**Purpose:** Money — Peer-to-Peer Electronic Cash System  
**Author:** ROUAISSI AYMEN
