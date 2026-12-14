# Privacy and ZBTC-Q Roadmap

## Status

Privacy and post-quantum functionality are research and roadmap items. Neither is implemented in the current bootstrap. No claim of complete privacy or quantum resistance is made.

## Optional shielded transactions

The intended user experience includes transparent transactions and optional shielded transactions. Research areas inspired by Zcash include:

- Shielded notes and commitments.
- Nullifiers and double-spend prevention.
- Zero-knowledge proof generation and verification.
- Encrypted note data and wallet scanning.
- Viewing keys, backup, and recovery.
- Transparent/shielded value flows and fee payment.
- Proof-system assumptions, performance, and auditability.

A proof system must be selected only after reviewing its security model, implementation maturity, trusted-setup assumptions (if any), performance, licensing, and maintenance. C17 implementation does not mean cryptographic primitives or proof systems should be invented from scratch.

## ZBTC-Q post-quantum roadmap

ZBTC-Q is a planned cryptographic-agility and migration program.

Candidate standards:
- ML-DSA (FIPS 204) and SLH-DSA (FIPS 205) for digital signatures.
- ML-KEM (FIPS 203) for key establishment where applicable. ML-KEM is not a digital-signature algorithm.

Research must cover key and address formats, transaction authorization, wallet support, key migration, backup/recovery, note encryption, viewing keys, and the quantum assumptions of any zero-knowledge proof system.

Hybrid classical/post-quantum designs must be specified and reviewed before activation. Algorithm identifiers and versioning must prevent downgrade and cross-protocol confusion.

## Security requirements

- Use vetted implementations and documented parameter sets.
- Define domain separation and protocol context.
- Include interoperability and negative test vectors.
- Assess signature and proof sizes, verification costs, and mobile constraints.
- Obtain independent cryptographic review before production use.
