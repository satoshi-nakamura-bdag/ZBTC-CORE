# ZBTC TCP Peer Transport

The node-side TCP transport carries the existing bounded ZBTC P2P frame format
over stream sockets. It provides outbound host/port connection establishment,
complete-frame writes, and complete-frame reads with monotonic I/O deadlines.

## API

- `zbtc_p2p_tcp_listen(bind_host, port, backlog)` binds a bounded inbound listener; a null host listens on all interfaces and port zero requests an ephemeral port. Backlog is restricted to 1..128.
- `zbtc_p2p_tcp_accept(listener_fd, timeout_ms)` accepts one inbound peer with a monotonic deadline.

- `zbtc_p2p_tcp_connect(host, port, timeout_ms)` opens an outbound TCP socket.
- `zbtc_p2p_tcp_send_frame(...)` encodes and sends one bounded frame.
- `zbtc_p2p_tcp_receive_frame(...)` reads and validates the fixed frame header
  length before reading the bounded payload into caller-owned storage.

The receive API does not allocate based on an untrusted peer length. The caller
sets the maximum accepted frame size through its buffer capacity. If receive
fails after consuming part of a frame, close that connection; do not reuse a
stream whose frame boundary is unknown.

DNS resolution is performed by the platform resolver and is outside the TCP
connect timeout. The connect timeout applies to each resolved address attempt.
This initial transport is POSIX (Linux, Android, and Unix) node infrastructure;
it does not make browser JavaScript capable of opening raw TCP sockets. A web
wallet will require a separately secured WebSocket gateway or a native client.

This transport is not peer discovery, header synchronization, consensus
validation, or a public bootstrap service. Those are subsequent milestones.
