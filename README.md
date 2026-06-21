# Multi-Threaded TCP Chat Server (C++)

A real-time, multi-client chat application built from scratch in C++ using raw TCP sockets and multi-threading — no external libraries or frameworks.

## Overview

This project implements a chat server capable of handling multiple clients simultaneously. Each client runs on its own thread, allowing real-time, two-way communication between all connected users — similar in concept to the backend of apps like WhatsApp or Discord, built at the socket level.

## Features

- **Multi-client support** — server handles multiple simultaneous connections using threads
- **Real-time broadcasting** — messages from one client are instantly relayed to all others
- **Thread-safe operations** — uses `std::mutex` to prevent race conditions when multiple threads access the shared client list
- **Concurrent send/receive** — each client runs separate threads for sending and receiving, enabling simultaneous two-way chat
- **Custom usernames** — messages are tagged with the sender's username
- **Configurable server IP** — clients can connect to any server on the local network, not just localhost
- **Graceful disconnect handling** — server detects and cleans up disconnected clients

## Tech Stack

- **Language:** C++
- **Networking:** Winsock2 (Windows Sockets API)
- **Concurrency:** `std::thread`, `std::mutex`
- **Protocol:** TCP

## How It Works

1. The server creates a socket, binds it to port `8080`, and listens for incoming connections.
2. Each time a client connects, the server spawns a new thread (`handleClient`) dedicated to that client.
3. When a client sends a message, the server broadcasts it to all other connected clients using a thread-safe loop protected by a mutex.
4. On the client side, one thread continuously listens for incoming messages while the main thread handles sending — allowing the user to send and receive messages at the same time.

## Getting Started

### Prerequisites
- A C++ compiler with threading support (MinGW-w64 recommended on Windows)
- Windows OS (uses Winsock2; would need minor changes — e.g., `<sys/socket.h>` — to run on Linux/macOS)

### Build

```bash
g++ -o server server.cpp -lws2_32 -lpthread
g++ -o client client.cpp -lws2_32 -lpthread
```

### Run

**1. Start the server:**
```bash
./server
```

**2. Start one or more clients (in separate terminals):**
```bash
./client
```
You'll be prompted to enter:
- The server's IP address (press Enter to use `localhost` if running on the same machine)
- A username

**3. To chat across different devices on the same Wi-Fi network:**
- Find the server machine's local IP using `ipconfig` (Windows) and look for the IPv4 Address.
- On the client, enter that IP address when prompted instead of pressing Enter.

**4. To exit:** type `quit` in any client.

## What I Learned

- How TCP client-server communication works at the socket level (`bind`, `listen`, `accept`, `connect`, `send`, `recv`)
- How to manage multiple concurrent connections using threads
- Race conditions and how to prevent them using mutexes
- Debugging real-world toolchain issues (compiler/threading library compatibility on Windows)

## Future Improvements

- Private (1-to-1) messaging between specific users
- Persistent chat history (saved to a file or database)
- Encryption for secure messaging
- Cross-platform support (Linux/macOS sockets)
