# P2P Frame V1 Draft

Status: implementation draft; not a frozen network protocol.

## Frame layout

All integer fields are unsigned little-endian values.

| Offset | Size | Field |
| ---: | ---: | --- |
| 0 | 4 | Magic bytes: ASCII `ZBTP` |
| 4 | 2 | Frame version: `1` |
| 6 | 2 | Message type; zero is invalid |
| 8 | 4 | Payload length |
| 12 | 32 | SHA-256d checksum of the payload |
| 44 | Variable | Payload |

The maximum payload is 2,097,152 bytes. A frame must contain exactly the declared payload length; trailing bytes and truncation are rejected. Empty payloads are permitted and use the SHA-256d digest of the empty byte string.

## Implementation properties

- Encoding uses caller-provided output memory and performs no allocation.
- Decoding returns a zero-copy view into the caller's encoded buffer.
- The checksum detects accidental corruption; it does not authenticate a peer or protect against an active attacker.
- The version and message-type registry are intentionally small placeholders.

## Not specified

This draft does not define network-specific magic, peer identity, handshake negotiation, encryption, message schemas, peer discovery, address gossip, peer scoring, rate limits, synchronization, or denial-of-service policy. These must be specified and tested before public testnet use. The frame format may change before protocol freeze.
