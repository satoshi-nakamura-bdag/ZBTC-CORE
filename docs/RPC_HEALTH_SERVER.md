# ZBTC Node Read-Only Health Endpoint

## Purpose

The node exposes a minimal HTTP health endpoint so the ZBTC Web Wallet can verify that it reached a ZBTC Testnet service. This endpoint is not a wallet API and does not expose balances, keys, transaction submission, or administrative controls.

## Run locally

After building the project:

```sh
./build/zbtc-node --health-server
```

The default listener is `127.0.0.1:18444`. Check it with:

```sh
curl -i http://127.0.0.1:18444/health
```

The response reports `chain_ready: false` and `height: 0`. These values are intentional: the current executable does not initialize or validate a blockchain.

## Browser origin

For local browser development, pass the exact allowed origin:

```sh
./build/zbtc-node --health-server 127.0.0.1 18444 http://localhost:5500
```

For the public wallet, run the node service behind a TLS-terminating reverse proxy. Keep the node listener bound to loopback and pass the exact deployed wallet origin as the fourth command-line argument. Do not expose the plain HTTP listener directly to the public internet.

Example origin for GitHub Pages:

```text
https://satoshi-nakamura-bdag.github.io
```

## Contract

The endpoint accepts only `GET /health` and returns:

```json
{
  "service": "zbtc-node",
  "network": "testnet",
  "status": "ok",
  "chain_ready": false,
  "height": 0
}
```

- Requests are bounded to 4096 bytes.
- Responses are bounded to 1024 bytes.
- An `Origin` header is accepted only when it exactly matches the configured allowed origin.
- Responses use `Cache-Control: no-store`.
- The endpoint does not set permissive wildcard CORS.
- Unknown paths do not expose additional methods or data.

## Limitations

This is a health-only HTTP service. It does not implement peer-to-peer sockets, chain synchronization, consensus, block storage, wallet RPC, address balances, transaction broadcast, or a usable Testnet. A successful health response proves only that the health service is reachable.
