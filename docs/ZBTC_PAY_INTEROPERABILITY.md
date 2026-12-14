# ZBTC Pay — Payment Interoperability Design

## Status

Proposal only. This document defines a product and integration direction; it does not claim that card issuance, NFC payments, POS acceptance, or payment-network certification has been implemented.

## Objective

ZBTC Pay is the payment interoperability layer around the ZBTC money network. Its purpose is to make native ZBTC usable from everyday devices and merchant checkout systems without changing the Layer 1 consensus protocol or weakening self-custody.

The ZBTC blockchain remains an independent peer-to-peer electronic cash system. Card, merchant, mobile, and processor integrations are optional edge services and must not become consensus dependencies.

## Supported experience targets

1. **Mobile wallets:** Android and iOS applications capable of creating and signing ZBTC payments locally.
2. **QR checkout:** merchant-presented and customer-presented QR payment requests with network, amount, expiry, and request identifiers.
3. **NFC checkout:** tap-to-pay communication between a wallet device and a compatible terminal or merchant device. NFC transports a payment request; it does not itself authorize a blockchain spend.
4. **Merchant POS:** integration libraries and a documented API for point-of-sale software to create invoices, monitor confirmations, and reconcile payments.
5. **Wearables and other devices:** companion-device approval and payment-request presentation where secure key storage and platform permissions permit.
6. **Optional payment cards:** virtual or physical cards issued and operated through a regulated card issuer/program manager and processor. A card program may convert ZBTC to fiat or another supported settlement asset at checkout under disclosed terms.

## Two distinct payment paths

### A. Native ZBTC merchant payment

- The merchant creates a payment request containing the ZBTC network identifier, destination, amount, expiry, and a unique invoice identifier.
- The customer scans a QR code or taps an NFC-enabled checkout device to receive that request.
- The customer's wallet validates the request and constructs and signs the transaction locally.
- The transaction is broadcast to the ZBTC peer-to-peer network.
- The merchant receives payment status through its own node or an independently operated payment gateway.
- The merchant chooses its own confirmation and risk policy. A zero-confirmation display must never be represented as irreversible settlement.

This path preserves native ZBTC settlement and avoids requiring a card network.

### B. Card-network payment

- A regulated issuer or program manager establishes the card program and provides required customer onboarding, safeguarding, authorization, settlement, and dispute processes.
- The card is issued under the issuer's applicable scheme sponsorship and processor arrangements.
- At authorization, the program applies its disclosed conversion, liquidity, compliance, and risk policies.
- The merchant receives settlement through the card ecosystem in the merchant's supported settlement currency.
- ZBTC custody, conversion, and redemption arrangements must be explicit. The card issuer or processor must not be described as a native ZBTC protocol feature.

ZBTC cannot independently issue a Visa or Mastercard card or claim acceptance at all card terminals. Such access requires approval, sponsorship, certification, and contracts with the relevant regulated entities and payment networks.

## Security principles

- Self-custody is the default for native wallet payments.
- Never export wallet seed phrases or private keys to merchants, POS terminals, gateways, or card processors.
- Do not store raw cardholder data or sensitive authentication data in ZBTC wallet or node software.
- Use tokenized card credentials and issuer/processor-hosted card-data environments.
- Separate card credentials from blockchain signing keys; use independent key hierarchies and explicit user authorization.
- Require transaction details to be displayed and confirmed by the wallet before signing.
- Protect QR and NFC requests against substitution, replay, expiry abuse, and amount/destination confusion.
- Use authenticated APIs, TLS, scoped credentials, rate limits, idempotency keys, audit logs, and signed webhooks.
- Design for lost-device recovery, key rotation, revoked sessions, merchant fraud, chargebacks on card rails, and chain reorganization.
- Do not claim offline finality. Offline acceptance, if ever explored, requires a separately specified risk model and must be clearly marked as provisional.

## Interoperability and compliance work

The implementation and certification plan must evaluate the current requirements applicable to each target market and partner, including:

- NFC Forum and ISO/IEC 14443 transport compatibility.
- ISO/IEC 7816 smart-card interfaces where applicable.
- EMVCo specifications and payment-network certification for card-present programs.
- PCI DSS scope and controls for any system that stores, processes, or transmits cardholder data.
- Applicable electronic-money, payment-services, consumer-protection, AML/CFT, sanctions, privacy, and data-protection requirements.
- Mobile-platform secure storage, biometric authorization, and NFC entitlement restrictions.

Standards references are engineering targets, not a claim of certification or compliance. Qualified assessors, issuers, acquirers, and legal counsel must confirm the applicable obligations before launch.

## Proposed component boundaries

- **ZBTC Wallet:** native key management, payment construction, local signing, QR/NFC request handling.
- **ZBTC Pay SDK:** documented client libraries for merchant checkout integrations; no consensus logic.
- **Merchant Gateway:** invoice lifecycle, node connectivity, confirmation tracking, signed webhooks, reconciliation.
- **Issuer/Processor Adapter:** isolated integration with a licensed card issuer and processor; no access to wallet seed phrases.
- **Card Management Interface:** issuer-controlled card lifecycle and tokenized credential display; sensitive card operations remain in the issuer environment.
- **Device Integrations:** platform-specific NFC, secure storage, biometric prompts, and companion-device support.

These components must remain outside the deterministic consensus core. The network must continue validating and transferring ZBTC even if every ZBTC Pay service is unavailable.

## Delivery sequence

1. Specify a versioned payment-request format and threat model.
2. Implement QR-based native merchant payments using the ZBTC wallet and a merchant test application.
3. Implement invoice tracking, confirmation policy, reconciliation, and authenticated webhooks.
4. Add NFC request transport after QR flows and security review are stable.
5. Publish Android integration guidance and a reference POS application; evaluate iOS and wearable platform constraints.
6. Conduct independent security review and pilot with merchants.
7. Explore a virtual/physical card pilot only after securing a regulated issuer/program manager, processor, scheme sponsorship, and market-specific legal review.
8. Pursue applicable certifications and controlled rollout; never imply universal card acceptance before approval.

## Explicit non-goals

- Making ZBTC a general-purpose smart-contract platform.
- Making payment gateways or card processors mandatory for native ZBTC transactions.
- Giving merchants or payment partners control of user private keys.
- Claiming that NFC alone provides payment-network acceptance.
- Claiming Visa/Mastercard compatibility, PCI compliance, EMV certification, or regulatory authorization before independently verified approval.
- Promising instant or irreversible settlement where consensus and reorganization risk do not support it.

## Acceptance criteria for a first native-payment release

- A wallet can parse and validate a versioned payment request.
- The user sees and confirms the exact network, destination, amount, and expiry before signing.
- QR checkout completes a native ZBTC transaction on a test network.
- A merchant gateway can track mempool, confirmation, and reorganization states without controlling funds.
- Webhook delivery is authenticated, replay-safe, and idempotent.
- Tests cover malformed requests, wrong-network requests, expired requests, duplicate invoice identifiers, amount substitution, destination substitution, replay, gateway outage, and chain reorganization.
- Documentation clearly distinguishes native ZBTC settlement from card-network fiat settlement.
