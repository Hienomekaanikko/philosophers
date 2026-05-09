For this project AI was used for creating the readme. (Claude)

# Philosophers

A simulation of the classic **Dining Philosophers** problem, used to explore multithreading, mutex synchronization, and deadlock prevention in C.

---

## The Problem

N philosophers sit around a circular table. Each has one fork to their left. To eat, a philosopher needs **two forks** — their own and the one from their neighbour. The challenge: avoid deadlocks (everyone waiting forever) and data races (two threads accessing the same fork simultaneously) while keeping philosophers alive.

---

## Usage

```
./philo <number_of_philosophers> <time_to_die> <time_to_eat> <time_to_sleep> [number_of_times_each_philosopher_must_eat]
```

All times are in milliseconds. The last argument is optional.

```
./philo 5 800 200 200
./philo 5 800 200 200 7
```

**Output** — each action is printed as `<timestamp_ms> <philosopher_id> <action>`:

```
0 1 has taken a fork
0 1 has taken a fork
0 1 is eating
0 2 has taken a fork
200 1 is sleeping
...
800 3 died
```

---

## How Deadlocks Are Prevented

**Fork assignment — crossing arms:**
Each philosopher owns their left fork as a mutex. The right fork is a pointer to a neighbour's mutex. Odd-numbered philosophers point right, even-numbered point left (crossing arms). This inconsistency in acquisition order breaks the circular wait condition that causes deadlocks.

**Fork locking order:**
Even-numbered philosophers lock right then left; odd-numbered lock left then right. This further prevents all philosophers from grabbing one fork simultaneously and stalling.

**Waiting room:**
A `limit` counter ensures at most `n-1` philosophers eat at the same time, guaranteeing at least one philosopher can always make progress.

**Thinking delay:**
After eating and sleeping, philosophers think for a calculated duration before trying to eat again. For odd counts of philosophers (inherently harder to schedule), the delay is 75% of `(time_to_die - time_to_eat - time_to_sleep)`; for even counts it is 15%.

---

## Death Detection

A dedicated **monitor thread** runs alongside the philosopher threads. It loops through all philosophers every millisecond, checking whether any has gone without eating for longer than `time_to_die`. When a death is detected, it sets a shared `stop_simulation` flag (protected by a mutex) and the simulation halts cleanly. All philosopher threads check this flag before each action and exit immediately when it is set.

---

## Structure

| File | Responsibility |
|------|---------------|
| `main.c` | Entry point, argument parsing, cleanup |
| `init.c` | Allocate and initialize all mutexes and philosopher structs |
| `simulation.c` | Spawn philosopher threads and the monitor thread |
| `monitoring.c` | Monitor thread — death detection and meal-count termination |
| `routines.c/2` | Philosopher lifecycle: eat, sleep, think; fork locking; waiting room |
| `validate_input.c` | Argument validation |
| `time.c` | Millisecond timestamp utilities |
| `utils.c/2` | String helpers, error output |
| `philosophers.h` | Shared structs (`t_philo`, `t_data`) and function declarations |

---

## Building

```
make        # builds ./philo
make re     # rebuild from scratch
make fclean # remove objects and binary
```
