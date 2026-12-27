# minitalk

Two programs that talk to each other using only two Unix signals. The client sends a message one bit at a time, the server puts the bits back together and prints it.

## Usage

```sh
make start
./server                       # prints its PID
./client <PID> "Hello 42"      # from another terminal
```

## How it works

- `SIGUSR1` means 1 and `SIGUSR2` means 0. Eight signals make a character.
- After each bit the server answers with a signal, and only then the client sends the next one. Nothing gets lost, whatever the length of the message.
- If the PID is not valid or the server stops answering, the client says so and exits.

| File | What it does |
|:--|:--|
| `SRCS/server.c` | Receives the bits and prints the characters |
| `SRCS/client.c` | Checks the PID and sends the message |
| `SRCS/ack_utils.c` | Signal handlers and acknowledgements |

## Read more, in Italian

- [Come funziona, passo per passo](docs/come-funziona.md)
- [The article on my blog](https://diegomontanari.com/2025/09/28/segnali-unix-il-cuore-della-comunicazione-tra-processi-minitalk-42/)
