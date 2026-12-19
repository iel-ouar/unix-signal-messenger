# Minitalk · Unix signal messaging

Two C programs exchange a text message using Unix signals. The client sends one bit at a time and waits for the server to acknowledge it before continuing.

## Run on Linux

Build both programs and start the server in one terminal.

```sh
make
./server
```

The server prints its process ID. In a second terminal, replace `12345` with that ID and run:

```sh
./client 12345 "Hello, 42!"
```

The message appears in the server terminal. Use Ctrl+C there to stop the server.

## Protocol

1. [The client](client.c) contacts the server using its PID.
2. It sends each byte from the most significant bit to the least significant bit. `SIGUSR1` represents one and `SIGUSR2` represents zero.
3. [The server](server.c) acknowledges each step with `SIGUSR1`, reconstructs each byte and prints the message.

Send one message at a time. The receiver uses shared state while assembling a character.

Part of the 42 Network curriculum at 1337 Coding School.
