# C++ Linux TCP Gateway — Framed Message Prototype

A small Linux socket-programming project demonstrating TCP connection handling, length-prefixed message framing, partial-read/partial-write loops, payload bounds checks and concurrent client sessions.

## Build and test
```sh
make
make test
```
The test starts a local TCP server and sends a framed sample quote message from the client.

## Design notes
- TCP is a byte stream: `read_full` and `write_full` handle partial I/O and EINTR.
- A 32-bit network-byte-order length prefix frames each payload.
- Payload length is bounded before allocation.
- Each connected client is handled by a dedicated thread. This is not an epoll/io_uring event loop and is not a low-latency production gateway.

## Future work
Add epoll-based nonblocking I/O, explicit connection state machines, bounded queues, backpressure, metrics, protocol serialization, fuzz tests, rate limits and packet-capture-based performance evaluation. Add UDP market-data receive separately with sequence-gap and packet-loss accounting.

## Limitations
The protocol is an educational echo framing protocol, not FIX, OUCH or an exchange order-entry protocol. No external exchange connection, UDP multicast, production trading or latency guarantees are implemented.
