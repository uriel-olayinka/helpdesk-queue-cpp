# Help Desk Ticket System (C++)

A command-line help desk for a university IT office, built on my own **circular-array queue** and **array-based undo stack** (no `std::queue` or `std::stack`).

Author: Uriel Olayinka

## The problem

A university IT help desk receives requests all day: password resets, broken printers, Wi-Fi problems. Tickets must be served in arrival order, agents must be able to undo their last action, and the manager wants to search, cancel and print tickets at any time. The program also simulates a full day from a CSV file to compare waiting times with one agent and with two.

## Features

| Command | What it does |
|---|---|
| `add` | Adds a ticket (name, category, minutes, arrival time) with the next id |
| `serve` | Serves the ticket at the front of the line |
| `print` | Lists waiting tickets front to rear with the total waiting minutes |
| `search id <n>` / `search name <name>` | Shows the ticket's position and estimated wait (minutes of everyone in front) |
| `cancel <id>` | Removes a ticket from anywhere in the line without changing the order of the others |
| `undo` | Reverses the last add, serve or cancel (a cancelled ticket returns to its old position) |
| `load <file>` / `save <file>` | Reads tickets from a CSV file / saves the waiting line at closing time |
| `simulate <file>` | Replays a day with 1 and 2 agents and reports average and longest waits |
| `history` | Shows the undo stack, newest first |

## Class design

| Class | Built on | Role |
|---|---|---|
| `Ticket` | struct | id, student name, category, minutes needed, arrival time |
| `TicketQueue` | circular array | The waiting line (first in, first out) |
| `ActionStack` | array | The undo history (last in, first out) |
| `HelpDesk` | queue + stack | Applies the help desk rules and logs every action |
| `simulateDay` | `HelpDesk` | Replays a CSV day with any number of agents |

**Which operations use the queue and which use the stack**

| Operation | Queue | Stack |
|---|---|---|
| add | enqueue at the rear | push `ADD` |
| serve | dequeue from the front | push `SERVE` |
| cancel | remove from the middle, shifting later tickets forward | push `CANCEL` with the old position |
| print, search | walk from front to rear | — |
| undo | remove at rear / insert at front / insert at old position | pop |
| simulate | dequeue in arrival order | — |

**Why a stack for undo:** undo always reverses the most recent action, which is last in, first out. By the time an action is undone, everything after it has already been undone, so the queue looks exactly like it did right after that action, and the saved position is still correct.

**Circular array:** positions in line map to array slots with `(front + position) % capacity`, so serving from the front never shifts the whole array.

### Running time

| Operation | Time |
|---|---|
| add, serve | O(1) |
| search, cancel | O(n) |
| undo add | O(1) |
| undo serve / undo cancel | O(n) (shifts tickets to reopen the spot) |

## Project structure

```
helpdesk-queue-cpp/
├── src/        Ticket, TicketQueue, ActionStack, HelpDesk, Simulation, Utils, main
├── tests/      test_m1.cpp to test_m4.cpp (assert-based unit tests)
├── data/       tickets.csv (sample morning of 24 tickets)
├── Makefile
└── README.md
```

## Build and run

Requires `g++` with C++17.

```bash
make            # builds ./helpdesk
make test       # builds and runs all unit tests
./helpdesk
```

Without `make`:

```bash
g++ -std=c++17 -Wall -Wextra -Isrc src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp src/Simulation.cpp src/main.cpp -o helpdesk
```

## CSV format

```
arrival,name,category,minutes
09:00,Maya Chen,Password,10
09:03,Liam Okafor,Wi-Fi,15
```

Rows must be in arrival order. Names and categories cannot contain commas. Bad rows are skipped and reported by line number. `save` writes the same format, so a saved file can be loaded again.

## Sample session

```
Help Desk Ticket System. Type 'help' for commands.
> load data/tickets.csv
Loaded 24 ticket(s) from data/tickets.csv.
> search name Omar Haddad
Ticket #10 (Omar Haddad) is at position 10 of 24. Estimated wait: 95 min.
> cancel 4
Cancelled: #4  09:12  Noah Patel  [Software]  20 min
> search id 10
Ticket #10 (Omar Haddad) is at position 9 of 23. Estimated wait: 75 min.
> serve
Now serving: #1  09:00  Maya Chen  [Password]  10 min
> undo
Undid serve: ticket #1 (Maya Chen) is back at the front.
> undo
Undid cancel: ticket #4 (Noah Patel) is back at position 4.
> search id 10
Ticket #10 (Omar Haddad) is at position 10 of 24. Estimated wait: 95 min.
> quit
Goodbye.
```

## Simulation results (M4)

`data/tickets.csv` is a sample morning: 24 tickets arriving between 09:00 and 11:05, needing 265 minutes of work in total. Tickets are served first come, first served. Each ticket goes to the agent who becomes free first, and its wait is the time from arrival to the start of service.

| Agents | Average wait | Longest wait | Last ticket done |
|---|---|---|---|
| 1 | 71.8 min | 130 min (ticket #24) | 13:25 |
| 2 | 5.0 min | 11 min (ticket #9) | 11:15 |

With one agent, the desk receives more work than it can finish, so the line grows all morning. The longest wait belongs to the last student, and the agent works until 13:25. A second agent roughly matches the incoming work, so the line never builds up. The average wait drops by more than 90%, and the desk finishes over two hours earlier.

## Limitations

- The queue holds 200 tickets and the undo history holds 500 actions. If the history is full, new actions still happen but cannot be undone.
- Name search is exact and case-sensitive, and returns the first match.
- There is no redo.
- The simulation assumes each ticket takes exactly its listed minutes.