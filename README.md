# Client_Server_Chat

A simple TCP chat application written in C, built as a personal learning project to understand how client-server and client-to-client communication really works under the hood — sockets, `poll()`, message framing, and connection handling — without any high-level libraries or frameworks in the way.

The project runs entirely on a local network (or `localhost`) and consists of two programs:

- **`server.c`** — accepts multiple clients, registers their names, and routes messages between them.
- **`client.c`** — connects to the server, registers a name, and can send/receive messages.

## How it works

1. The **server** starts, binds to a port, and listens for incoming connections.
2. Each **client** connects, and the server asks it to register a name.
3. Once registered, a client can:
   - Send a **direct message** to another client by name.
   - **Broadcast** a message to all connected clients.
   - **Check** for any incoming messages.
   - **Disconnect** from the server.
4. The server uses `poll()` to handle multiple clients at the same time, without blocking on any single connection.

This mirrors (in a small, simplified way) how real chat servers manage many simultaneous connections and forward messages between users.

## Requirements

- Linux (uses POSIX sockets, `poll()`, and signals)
- `gcc` or any standard C compiler

## Building

```bash
gcc server.c -o server
gcc client.c -o client
```

## Usage

**1. Start the server first:**

```bash
./server
```

You should see:

```
Server listening on port 8080
```

**2. Start one or more clients (in separate terminals, or from other machines on the same network):**

```bash
./client
```

You'll be asked to register a name:

```
Please enter Your Name for Registration:
```

**3. Once connected, each client shows a small menu:**

```
Input (0) For Direct
      (1) For Write
      (2) For exit (Disconnect)
```

- **`0`** — Check for and read any incoming message.
- **`1`** — Send a message: you'll be prompted for a destination name (or type `exit` to leave), then the message text. Type a destination name that no one is using to broadcast it to everyone instead.
- **`2`** — Disconnect from the server.

## Configuration

The server address and port are set as constants at the top of `client.c`:

```c
#define PORT 8080
#define IP_ADDR "127.0.0.1"
```

Change `IP_ADDR` to the server's actual IP address if connecting from a different machine on the same network.

## Why this project exists

This isn't meant to be a production chat app — it's a hands-on exercise in:

- Opening and managing raw TCP sockets
- Handling multiple clients with `poll()` instead of threads
- Designing a simple message protocol between client and server
- Handling disconnects and signals (like `SIGPIPE`) gracefully

It's a stepping stone toward understanding what's really happening beneath tools like WhatsApp, Slack, or Discord when a message travels from one person to another.
