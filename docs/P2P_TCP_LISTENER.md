# ZBTC Inbound TCP Listener

The POSIX P2P transport now supports binding a TCP listener and accepting
inbound peer sockets with a monotonic timeout.

## API

- `zbtc_p2p_tcp_listen(bind_host, port, backlog, bound_port)` creates a
  nonblocking listener. A NULL host binds all interfaces; port zero requests
  an ephemeral port.
- `zbtc_p2p_tcp_accept(listener_fd, timeout_ms)` waits for one inbound
  connection and returns a close-on-exec peer descriptor.

The caller owns listener and accepted descriptors and must close them.
The listener remains nonblocking. Accepted peer sockets are blocking and can
be passed to the bounded frame send/receive helpers.

This layer deliberately does not impose a peer count or run a background
thread. The node's peer manager must enforce global/per-IP connection caps,
handshake deadlines, duplicate-peer policy, and orderly shutdown before
exposing a listener to untrusted networks. It is not yet a public bootstrap
network or a complete node.
