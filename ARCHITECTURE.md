# libwebrtc Architecture

## Overview

libwebrtc is a pure C implementation of WebRTC with full protocol stack support.

## Module Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    Application Layer                     │
│              (webrtc.h - Public API)                    │
└─────────────────────────────────────────────────────────┘
                           │
┌─────────────────────────────────────────────────────────┐
│                  PeerConnection API                      │
│         (peer_connection.c - Connection Management)      │
└─────────────────────────────────────────────────────────┘
                           │
        ┌──────────────────┼──────────────────┐
        │                  │                  │
┌───────▼────────┐ ┌──────▼──────┐ ┌────────▼────────┐
│  ICE/STUN/TURN │ │  DTLS/SRTP  │ │      SCTP       │
│   (Transport)  │ │  (Security) │ │  (DataChannel)  │
└───────┬────────┘ └──────┬──────┘ └────────┬────────┘
        │                  │                  │
        └──────────────────┼──────────────────┘
                           │
┌─────────────────────────────────────────────────────────┐
│              Platform Abstraction Layer                  │
│  (Threads, Mutex, Sockets, Time, Memory)                │
│         platform_posix.c / platform_windows.c           │
└─────────────────────────────────────────────────────────┘
```

## Protocol Stack

### 1. ICE (Interactive Connectivity Establishment)
- **Location**: `src/transport/ice.c`
- **Purpose**: NAT traversal and peer connectivity
- **Features**:
  - Candidate gathering (host, srflx, relay)
  - Connectivity checks
  - Candidate pair selection

### 2. STUN (Session Traversal Utilities for NAT)
- **Location**: `src/net/stun.c`
- **Purpose**: Discover public IP addresses
- **Features**:
  - Binding requests/responses
  - XOR-MAPPED-ADDRESS parsing
  - Transaction ID management

### 3. DTLS (Datagram Transport Layer Security)
- **Location**: `src/transport/dtls.c`
- **Purpose**: Secure key exchange
- **Features**:
  - Certificate fingerprint generation
  - Handshake management
  - Master secret derivation

### 4. SRTP (Secure Real-time Transport Protocol)
- **Location**: `src/transport/srtp.c`
- **Purpose**: Media encryption
- **Features**:
  - RTP packet protection
  - Authentication tag generation
  - Replay protection

### 5. SCTP (Stream Control Transmission Protocol)
- **Location**: `src/transport/sctp.c`
- **Purpose**: Reliable data channel transport
- **Features**:
  - Multi-stream support
  - Ordered/unordered delivery
  - Message fragmentation

### 6. SDP (Session Description Protocol)
- **Location**: `src/transport/sdp.c`
- **Purpose**: Session negotiation
- **Features**:
  - SDP parsing
  - SDP generation
  - Media description handling
  - ICE credentials management

## Data Flow

### Outgoing Data (Send)
```
Application Data
    │
    ▼
DataChannel API
    │
    ▼
SCTP Packetization
    │
    ▼
DTLS Encryption
    │
    ▼
ICE Transport
    │
    ▼
UDP Socket
```

### Incoming Data (Receive)
```
UDP Socket
    │
    ▼
ICE Demux
    │
    ▼
DTLS Decryption
    │
    ▼
SCTP Reassembly
    │
    ▼
DataChannel Callback
    │
    ▼
Application
```

## Connection Establishment Flow

1. **Initialization**
   - Create PeerConnection
   - Initialize ICE agent
   - Create DTLS context
   - Generate local credentials

2. **Offer/Answer Exchange**
   - Gather ICE candidates
   - Generate SDP offer/answer
   - Exchange via signaling channel

3. **ICE Connectivity**
   - Perform STUN binding
   - Execute connectivity checks
   - Select candidate pair

4. **DTLS Handshake**
   - Verify fingerprints
   - Exchange keys
   - Derive SRTP keys

5. **SCTP Association**
   - Establish SCTP connection
   - Open data channels

6. **Data Transfer**
   - Send/receive application data
   - Maintain connection state

## Platform Abstraction

### Thread Management
- `webrtc_thread_create()` - Create thread
- `webrtc_thread_join()` - Wait for thread
- `webrtc_thread_destroy()` - Cleanup thread

### Synchronization
- `webrtc_mutex_create()` - Create mutex
- `webrtc_mutex_lock()` - Acquire lock
- `webrtc_mutex_unlock()` - Release lock
- `webrtc_mutex_destroy()` - Cleanup mutex

### Network I/O
- `webrtc_socket_create()` - Create socket
- `webrtc_socket_bind()` - Bind to address
- `webrtc_socket_sendto()` - Send datagram
- `webrtc_socket_recvfrom()` - Receive datagram
- `webrtc_socket_close()` - Close socket

### Time Functions
- `webrtc_time_ms()` - Get monotonic time
- `webrtc_sleep_ms()` - Sleep for milliseconds

### Memory Management
- `webrtc_malloc()` - Allocate memory
- `webrtc_calloc()` - Allocate zeroed memory
- `webrtc_realloc()` - Reallocate memory
- `webrtc_free()` - Free memory

## Security Considerations

1. **Certificate Validation**: DTLS fingerprints must be verified via signaling
2. **Key Derivation**: SRTP keys derived from DTLS master secret
3. **Replay Protection**: Sequence numbers prevent replay attacks
4. **Perfect Forward Secrecy**: New keys for each session

## Performance Optimization

1. **Zero-copy**: Minimize data copying in transport layer
2. **Lock-free**: Use atomic operations where possible
3. **Buffer pooling**: Reuse packet buffers
4. **Async I/O**: Non-blocking socket operations

## Future Enhancements

- [ ] Full TURN relay support
- [ ] OpenSSL/BoringSSL integration for DTLS
- [ ] libsrtp integration
- [ ] usrsctp integration
- [ ] Media codec support (Opus, VP8, H.264)
- [ ] Simulcast and SVC
- [ ] Bandwidth estimation
- [ ] Congestion control
