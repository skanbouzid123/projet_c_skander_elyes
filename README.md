# Project 1 - Packet Queue Management in a Network

Simulation of a router in C. Urgent packets are stored in a stack (LIFO),
normal packets in a queue (FIFO). When the router transmits, it always takes
an urgent packet first, and only uses the normal queue when the stack is empty.

## Compile and run

```
make
./router
```

(or without make: `gcc -Wall -o router main.c packet.c stack.c queue.c router.c`)

## Files

| File | Content |
|------|---------|
| `packet.h / packet.c` | `Packet` structure and `displayPacket` |
| `stack.h / stack.c` | linked stack: `createStack`, `isEmptyStack`, `push`, `pop`, `topStack` |
| `queue.h / queue.c` | linked queue: `createQueue`, `isEmptyQueue`, `enqueue`, `dequeue`, `frontQueue` |
| `router.h / router.c` | receive / transmit / display, and the menu (`simulateRouting`) |
| `main.c` | creates the two structures, runs the menu, frees memory |

## Data structures

Both structures use linked nodes allocated with `malloc`, because we don't
know in advance how many packets will arrive.

```
Stack (urgent)                Queue (normal)

top                           front                     rear
 |                              |                         |
 v                              v                         v
[P5] -> [P3] -> NULL          [P1] -> [P2] -> [P4] -> NULL
```

- push: new node points to the old top, then becomes the top
- pop: top moves to the next node, the old node is freed
- enqueue: new node is linked after rear, then becomes rear
- dequeue: front moves to the next node, the old node is freed. If the queue
  becomes empty, rear is also set to NULL.

All operations are O(1).

## Tests

| # | Scenario | Expected | Result |
|---|----------|----------|--------|
| 1 | add one normal packet | packet in the queue | OK |
| 2 | add one urgent packet | packet in the stack | OK |
| 3 | P1, P2, P3 normal then transmit x3 | P1, P2, P3 (FIFO) | OK |
| 4 | P1, P2, P3 urgent then transmit x3 | P3, P2, P1 (LIFO) | OK |
| 5 | P1 n, P2 n, P3 u, P4 n, P5 u then transmit x5 | P5, P3, P1, P2, P4 | OK |
| 6 | transmit with empty router | "No packet to transmit." | OK |
| 7 | add one normal packet, transmit it, display | queue empty, no crash | OK |
| 8 | mix of add / transmit / display | structures stay correct | OK |
| 9 | quit with packets still stored | everything freed (checked with valgrind) | OK |
