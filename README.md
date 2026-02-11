_This project has been created as part of the 42 curriculum by megiazar_

# `PHILOSOPHERS`

## DESCRIPTION

<span style="color:rgba(83, 212, 32, 1)">Philosophers with threads and mutexes</span>

## INSTRUCTIONS

### Clone the repository
git clone 
cd philo
make

### Clean build

| Command       | Description                              |
|--------------|------------------------------------------|
| `make clean`  | Remove object files                      |
| `make fclean` | Remove object files and executable       |
| `make re`     | Rebuild the project from scratch         |


### Usage
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

### Example
```bash
./philo 5 800 200 200
- Simulation stops while someone dies

./philo 5 800 200 200 7
- Simulation ends when each philosopher has eaten 7 times

./philo 1 800 200 200
- The philosopher will take one fork and die after 800ms

./philo 4 310 200 200
- Starvation Scenario
```
---
## SKILLS

This project explores concurrency, synchronization, and resource management in C by implementing the Dining Philosophers problem.

It focuses on preventing deadlocks, race conditions, and starvation while maintaining clean architecture and predictable behavior under timing constraints.

- C (POSIX threads, fork, semaphores)
- Concurrency & synchronization
- Deadlock avoidance strategies
- Process lifecycle management
- Time-based simulations
- Debugging multithreaded programs
---
## ARCHITECTURE

- Centralized state management to avoid philosopher-to-philosopher coupling
- Asymmetric fork acquisition to reduce deadlock risk
- Separate monitoring logic to enforce timing constraints
- Graceful shutdown using shared flags / exit codes
---
## RESOURSES:

- <span style="color:rgba(2, 60, 118, 1)">[`INTRODUCTION TO PARALLEL COMPUTING`](https://hpc.llnl.gov/documentation/tutorials/introduction-parallel-computing-tutorial)
- <span style="color:rgba(2, 60, 118, 1)">[`YOUTUBE - CODEVAULT`](https://www.youtube.com/watch?v=d9s_d28yJq0)
- <span style="color:rgba(2, 60, 118, 1)">[`GITHUB OF SOMEONE SMARTER`](https://github.com/Thuggonaut/42IC_Ring03_Philosophers/blob/main/philo_take1/src/utils.c)
- <span style="color:rgba(2, 60, 118, 1)">[`UNDERSTANDING MUTEXES AND SEMAPHORES: PREVENTING DEADLOCKS AND STARVATION IN CONCURRENT PROGRAMMING`](https://medium.com/@sylvain.tiset/understanding-mutexes-and-semaphores-preventing-deadlocks-and-starvation-in-concurrent-programming-6bc477b7b7a9)
- <span style="color:rgba(2, 60, 118, 1)">[`MUTEX LOCK FOR LINUX THREAD SYNCHRONIZATION`](https://www.geeksforgeeks.org/linux-unix/mutex-lock-for-linux-thread-synchronization/)

