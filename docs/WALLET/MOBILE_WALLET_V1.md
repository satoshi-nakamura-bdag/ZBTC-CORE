# ZBTC Mobile Wallet V1

**Product order:** Android mobile wallet first; desktop ZBTC Core Wallet follows after the mobile wallet foundation is stable.

## Product direction

Build a compact, premium self-custody wallet with a restrained silver-on-black visual system. The interaction model should be simple and card-like, inspired by the clarity of hardware-wallet companion apps without copying proprietary layouts, artwork, or branding.

## V1 screens

1. Home: ZBTC balance, network status, receive/send shortcuts, recent activity.
2. Create wallet: cryptographically secure entropy, seed generation, confirmation flow.
3. Restore wallet: validated recovery phrase import with clear warnings.
4. Receive: address display, QR encoding, copy/share actions.
5. Send: recipient, amount, fee estimate, transaction review, explicit confirmation.
6. Activity: confirmed, pending, and failed transaction states.
7. Security: app lock, biometric gate, encrypted backup, recovery phrase education.
8. Settings: network selection for development/test environments, currency display, privacy.

## Architecture

- Android UI: Kotlin and Jetpack Compose.
- Wallet and consensus-sensitive operations: native ZBTC C library through a narrow JNI boundary where practical.
- Keystore: Android Keystore protects a randomly generated wrapping key; encrypted wallet material remains authenticated and versioned.
- Networking: wallet talks to a verified ZBTC node/API. It must not trust a single unverified balance or fee response.
- QR: encode only a versioned ZBTC payment request; never place secret material in QR codes.
- Hardware integrations: NFC support is a later, separately reviewed capability. NFC is not a substitute for transaction authorization.

## Security gates

- Never hardcode keys, seed phrases, addresses, or the developer allocation destination.
- Never log secrets or expose them to clipboard by default.
- Require transaction detail review before signing.
- Verify address checksums, network identifiers, amounts, and fee bounds.
- Add backup/restore, tamper, malformed-input, and fuzz tests.
- Do not claim production security until independent review and device testing are complete.

## Current implementation status

This first Android commit is a UI foundation only. It intentionally displays an unavailable balance and a not-live network state. Buttons are visual placeholders; wallet creation, recovery, QR, transaction signing, networking, and biometric protection are not implemented yet.

## Desktop follow-up

After mobile wallet V1 reaches a tested release candidate, build ZBTC Core Wallet for desktop operating systems. Share reviewed wallet formats and native core code, but keep platform-specific secure storage and UI adapters separate.
