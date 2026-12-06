# Demonstration framing protocol

Each TCP message is: 4-byte unsigned payload length in network byte order, followed by payload bytes. The server responds with a 4-byte length, one status byte (0 success), then the echoed request. Both payload lengths are bounded to 65536. TCP partial I/O and EINTR are handled in server helper routines.

This protocol is a project exercise, not an exchange protocol. The server uses one thread per connection and does not claim event-loop performance.
