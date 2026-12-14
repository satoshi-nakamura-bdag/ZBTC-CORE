# ZBTC Web Wallet Direct P2P Connectivity Contract

## Status

This document supersedes the earlier health-endpoint-only wallet connectivity proposal. An HTTP health response is not a peer connection and must never be shown as evidence that the wallet is connected to ZBTC.

The repository does not yet contain a complete browser P2P client, secure WebSocket peer transport, peer discovery, or a running Testnet. This contract defines the required integration boundary; it does not claim those components are implemented.

## Network architecture

- Native ZBTC nodes and clients communicate over the versioned ZBTC P2P protocol using TCP.
- Browser wallets cannot open arbitrary raw TCP sockets. They connect to independently operated ZBTC peers through authenticated, encrypted WebSocket connections (WSS).
- A WSS endpoint is a transport for the same P2P protocol, not a wallet API or trusted balance service.
- The peer must expose the same framed message protocol and network identity used by native nodes.
- The wallet may use multiple independently operated bootstrap peers or DNS seeds for peer discovery. Discovery results are untrusted hints and cannot establish balances, transaction validity, or chain selection.
- The wallet independently validates headers, proof of work, chain selection, transaction inclusion and relevant proofs before displaying verified state.

## Required browser transport

The browser client must:

1. Require WSS for remote peers. Plain WS may be allowed only for an explicitly enabled local development environment.
2. Negotiate the ZBTC P2P protocol version and Testnet network identity before accepting application messages.
3. Enforce bounded frame sizes, message types, connection counts, deadlines and reconnect backoff.
4. Support multiple peers and detect peers that disagree about chain data.
5. Treat every peer message as untrusted input and validate it locally.
6. Never send private keys, mnemonic phrases, wallet seeds, backup passphrases or decrypted keystore material to a peer.
7. Avoid storing secrets in browser localStorage, session logs, URLs, analytics or console output.

## Protocol messages

The browser transport must carry the versioned native P2P messages, including the handshake and the subsequently specified synchronization and relay messages. Message schemas, size limits, network identifiers and compatibility rules must be frozen in a versioned protocol specification before public Testnet activation.

No browser-only balance, transaction-signing or wallet-gateway RPC is permitted as a substitute for P2P verification.

## Health and diagnostics

A future node health endpoint may be used by operators for local diagnostics and monitoring only. It is not part of wallet connectivity, peer discovery, consensus, chain synchronization or balance calculation. A health endpoint response must not change the wallet's connected-peer state.

## Release gate

Direct wallet connectivity is complete only when browser WSS peers interoperate with native TCP peers at the P2P message layer, the wallet verifies chain data locally, peer loss/reconnect and malicious-message cases are tested, and end-to-end Testnet send/receive succeeds without transmitting wallet secrets.
