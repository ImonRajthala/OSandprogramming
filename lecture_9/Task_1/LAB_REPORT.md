# Lab Report: Thread Creation and Race Conditions

Name: Imon Rajthala
Roll number:

## Objective

To create threads with pthreads and observe the race conditions caused by unsynchronized access to shared data.

## Tools

C, GCC, POSIX threads.

## Theory

Threads of a process share its code, data section and OS resources, but each has its own registers and stack. A race condition occurs when the result depends on the order in which threads access shared data.

## Procedure

1. `Q1.c`: start `bank_balance` at 1000. One thread adds 10 and another subtracts 10, each 100,000 times. The update is split into load, modify and store, with `sched_yield()` every 1000th iteration.
2. `Q2.c`: three threads each write their ID 5 times to a shared buffer, with `usleep(100)` between reading and updating the index.
3. Join the threads and print the results. No synchronization primitives are used to protect the shared data.

## Results

Sample run (GCC 13.3, 1 CPU core). Results vary between machines and runs.

Q1:

    Final balance: -989000 (expected 1000)

Q2:

    Log buffer: 13213
    Final log_index: 5 (expected 15)

## Analysis

In Q1 a thread stores a value calculated from an old copy of the balance, erasing the other thread's updates. In Q2 several threads obtain the same index, so later writes replace earlier ones. `sched_yield()` and `usleep()` make these interleavings more likely; they do not synchronize the threads.

## Conclusion

Unsynchronized updates to shared data can give wrong results. A mutex around each complete read-modify-write sequence would prevent this.
