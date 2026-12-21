# Peer-to-Peer File Sharing System

A hybrid peer-to-peer file-sharing prototype written in C for **COE 768 – Computer Networks** at Toronto Metropolitan University (Fall 2026). It combines a UDP index server for centralized content discovery with direct TCP file transfers between peers.

**Language:** C · **Platform:** Linux / POSIX · **Networking:** TCP, UDP, IPv4 sockets, `select()`

## System architecture

```mermaid
flowchart TB
    I[Index server: registry and provider selection]
    P1[Peer 1: original provider]
    P2[Peer 2: downloader and provider]
    P3[Peer 3: downloader]
    I <-->|UDP registration and discovery| P1
    I <-->|UDP registration and discovery| P2
    I <-->|UDP registration and discovery| P3
    P1 -->|TCP file transfer| P2
    P2 -->|TCP file transfer| P3
```

The index server stores content names, peer names, IPv4 addresses, TCP ports and usage counters in an in-memory registry. Each peer can act as both a content client and a content server. Once a peer downloads content, it attempts to register itself as an additional provider.

## Features

- **Content registration and discovery:** UDP-based communication with the index server.
- **Direct file transfers:** TCP connections between the requesting peer and a content provider.
- **Dynamic port allocation:** listening sockets receive available TCP ports assigned by the operating system.
- **I/O multiplexing:** POSIX `select()` monitors standard input and listening sockets.
- **Application-layer protocol:** the first byte of each protocol data unit identifies the requested operation or response.
- **Content replication:** downloaded content is automatically re-registered with the index server.
- **Provider selection:** usage counters are used to implement a least-used-provider selection strategy.
- **Content listing and deregistration:** peers can inspect registered content and remove registrations.

## Protocol overview

| Message type | Purpose | Transport |
| --- | --- | --- |
| `R` | Register content | UDP |
| `S` | Search for a content provider | UDP |
| `O` | List registered content | UDP |
| `T` | Deregister content | UDP |
| `D` | Request content from a peer | TCP |
| `C` | Return content data | TCP |
| `A` | Acknowledge an operation | Response |
| `E` | Report an error | Response |

The peer also provides a local quit command (`Q`) that attempts to deregister its content before exiting.

## Source files

| File | Responsibility |
| --- | --- |
| [index_server.c](index_server.c) | UDP index server, in-memory registry, registration, lookup, listing, deregistration and provider selection |
| [peer.c](peer.c) | Interactive peer, UDP requests, TCP listener, file transfer and automatic re-registration |

## Build and run

Requires Linux or WSL, GCC, and standard POSIX networking headers.

From the repository root:

```bash
gcc -Wall -Wextra index_server.c -o index_server
gcc -Wall -Wextra peer.c -o peer
```

The original coursework prototype compiles with warnings.

### Three-peer demonstration

Create separate working directories for the simulated peers and place a small test file in the first:

```bash
mkdir -p demo/peer1 demo/peer2 demo/peer3
printf 'Hello from peer 1\n' > demo/peer1/demo.txt
```

Open four terminals at the repository root:

```bash
# Terminal 1 - index server
./index_server 3000

# Terminal 2 - peer 1 (original provider)
cd demo/peer1 && ../../peer 127.0.0.1 3000

# Terminal 3 - peer 2
cd demo/peer2 && ../../peer 127.0.0.1 3000

# Terminal 4 - peer 3
cd demo/peer3 && ../../peer 127.0.0.1 3000
```

Enter a unique short peer name in each peer process.

1. In Peer 1, select `R` and enter `demo.txt` to register the original file.
2. In Peer 2, select `S` and enter `demo.txt` to search for and download it.
3. Wait for Peer 2 to re-register the received content.
4. In Peer 3, repeat the search to observe provider selection and replication.
5. Use `O` to list registered content.

A local loopback test demonstrated Peer 1 serving Peer 2, successful re-registration, and the index server selecting Peer 2 to supply Peer 3. The test also exposed a file-integrity limitation: the downloaded file contained extra bytes.

## Technical challenges and next steps

- **File integrity:** the current protocol uses fixed-size 100-byte content buffers. Replace them with length-aware, chunked TCP reads and writes and verify byte-for-byte integrity.
- **Registry handling:** improve provider selection after deregistration and in registries containing multiple content names.
- **Robust networking:** improve bounded parsing, address buffer sizing, socket cleanup, timeouts, and error handling.
- **Testing:** add automated integration tests for registration, discovery, transfer, capacity limits, invalid requests, and deregistration.

This is an educational prototype intended for a local, trusted network. It does not implement authentication, encrypted transport or a production-grade file transfer protocol.

## Acknowledgements

Developed as an individual academic project using the course-provided socket-programming starter code and protocol specification. AI-assisted tutoring, debugging and implementation guidance were used during development. Existing third-party and course material remain subject to their applicable terms.
