# ZBTC Web Wallet Testnet Connectivity Contract

## Scope

This is the first integration boundary for the ZBTC Web Wallet. It provides a read-only node health check only. It does not imply that a Testnet chain, validating node, wallet key management, balances, or transaction processing is available.

## Endpoint

The wallet sends:

```http
GET /health
Accept: application/json
```

The endpoint must be served over HTTPS when accessed from the public GitHub Pages wallet. Plain HTTP is accepted only for localhost development.

A successful response uses this exact JSON shape:

```json
{
  "service": "zbtc-node",
  "network": "testnet",
  "status": "ok",
  "chain_ready": false,
  "height": 0
}
```

- `service` identifies the ZBTC node service.
- `network` must equal `testnet`.
- `status` must equal `ok`.
- `chain_ready` is a boolean indicating whether a usable test chain state has been initialized.
- `height` is a non-negative safe integer representing the node's validated active-chain height. Until chain validation exists, implementations must not fabricate a positive height.

## Browser security requirements

- Do not expose wallet secrets, private keys, seed phrases, or unrestricted administrative RPC through this endpoint.
- Do not embed RPC credentials in the static website.
- Enable CORS only for explicitly approved wallet origins, including the deployed GitHub Pages origin when appropriate.
- Use HTTPS for remote endpoints.
- Return `Cache-Control: no-store`.
- Keep the endpoint read-only and bounded; reject unexpected methods and oversized responses.
- The wallet uses a short request timeout and does not send cookies or authorization headers.

## Current implementation status

- The web wallet now has an endpoint field and a real `GET /health` connectivity check.
- It validates the node identity and reports the node's chain readiness and height.
- The C17 node executable is currently a foundation stub and does not yet provide this HTTP endpoint.
- TCP P2P framing and handshake primitives do not constitute a running node or a Testnet.
- The next implementation step is a minimal, bounded HTTP health service in the node, followed by a real initialized Testnet chain and wallet protocol.

## Safety

A successful health response proves only that an endpoint answered with the expected identity fields. It does not prove consensus correctness, peer connectivity, chain synchronization, wallet safety, or transaction validity.
