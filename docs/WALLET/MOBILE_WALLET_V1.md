# ZBTC Mobile Wallet V1

**Platforms:** Android and iOS from the first mobile release. Desktop ZBTC Core Wallet follows later.

## Product direction

Build compact, premium, self-custody mobile applications with a restrained silver-on-black visual system. The interaction model should be simple and card-like, inspired by the clarity of hardware-wallet companion apps without copying proprietary layouts, artwork, or branding.

## Native applications

- Android: Kotlin + Jetpack Compose, minimum Android 8.0 (API 26).
- iOS: Swift + SwiftUI, minimum iOS 16.0.
- Both applications must implement the same reviewed wallet protocol, address format, transaction encoding, network rules, and security requirements.
- The consensus-sensitive and cryptographic core should be shared from the audited C library through narrow JNI (Android) and C/Objective-C bridging (iOS) interfaces where practical. Platform-specific secure storage and UI remain native.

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
- iOS UI: Swift and SwiftUI.
- Native core: shared C library with stable, versioned FFI boundaries.
- Android key protection: `AndroidWalletBlobStore` wraps an already encrypted wallet-keystore blob with a non-exportable AES-256-GCM key held by Android Keystore and stores the ciphertext in the app's no-backup directory.
- iOS key protection: `IOSWalletBlobStore` stores an already encrypted wallet-keystore blob in Keychain with `WhenUnlockedThisDeviceOnly` accessibility and synchronizable disabled. Do not imply that Secure Enclave stores arbitrary seed material directly.
- Both platform adapters accept encrypted keystore bytes only; they must never receive or log a plaintext seed. The existing C keystore primitive provides the passphrase-based encrypted blob format.
- Networking: wallets talk to verified ZBTC nodes/APIs. They must not trust a single unverified balance or fee response.
- QR: encode only a versioned ZBTC payment request; never place secret material in QR codes.
- NFC: later, separately reviewed capability. NFC is not a substitute for transaction authorization.

## Security gates

- Never hardcode keys, seed phrases, addresses, or the developer allocation destination.
- Never log secrets or expose them to clipboard by default.
- Require transaction detail review before signing.
- Verify address checksums, network identifiers, amounts, and fee bounds.
- Add backup/restore, tamper, malformed-input, and fuzz tests.
- Do not claim production security until independent review and device testing are complete.

## Current implementation status

The Android and iOS UI shells remain non-functional placeholders. Initial platform storage adapters have now been added: Android Keystore-backed AES-GCM wrapping for an encrypted blob, and iOS Keychain storage for an encrypted blob. These adapters are not yet wired into wallet creation or recovery, and they have not yet been validated with Android/iOS platform builds or device tests. Wallet creation, recovery phrase derivation, address generation, QR, transaction construction/signing, networking, balance/history, and biometric gating are still not implemented. This is not a usable wallet or a production security claim.

## Desktop follow-up

After Android and iOS mobile wallet V1 reach tested release candidates, build ZBTC Core Wallet for desktop operating systems. Share reviewed wallet formats and native core code, but keep platform-specific secure storage and UI adapters separate.
