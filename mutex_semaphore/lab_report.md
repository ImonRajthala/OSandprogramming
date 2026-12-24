# Lab Report: Thread Synchronization and Shared Memory Hazards

Imon Rajthala · ST5004CEM Operating Systems and Security · 24 December 2026

## Introduction

Threads of one process share its code, data section and operating system resources. Unsynchronized access to shared data can give results that depend on how the scheduler interleaves the threads. This is a race condition. This lab demonstrates race conditions with POSIX threads in C, using GCC under WSL, and looks at mutexes and semaphores as ways to control shared access.

## Question 1: Bank account race condition

Two threads update a shared balance of 1000 without a lock. One adds 10 and the other subtracts 10, each 100,000 times. Source: [q1_bank_race.c](q1_bank_race.c)

**Expected:** the balance can differ from 1000, because each update is a separate read, modify and write. Some runs may still give 1000.

**Observed (five runs):**

```
Final Balance: 956610
Final Balance: -999000
Final Balance: -932750
Final Balance: -991680
Final Balance: -925860
```

## Question 2: Shared log buffer corruption

Three threads each write five entries to a shared buffer. The labels 1, 2 and 3 stand in for thread IDs, and `usleep(100)` widens the race window. Source: [q2_log_race.c](q2_log_race.c)

![Question 2 source](screenshots/q2_1.png)
![Question 2 compile](screenshots/q2_2.png)
![Question 2 output](screenshots/q2_3.png)

**Observed:** `log_index` was 5 instead of 15 and the buffer held `33333`, so ten increments were lost. This suggests all three threads read the same index in each round and thread 3 wrote last.

## Scenario 1: Mutex synchronization

Each balance update is made while holding `account_lock`.

![Scenario 1 source](screenshots/scenario1_1.png)
![Scenario 1 compile](screenshots/scenario1_2.png)
![Scenario 1 output](screenshots/scenario1_3.png)

**Observed:** the final balance was 1000. The mutex lets only one thread at a time run the critical section, so no update is lost.

## Scenario 2: Semaphore connection pool

Five client threads share three database connections. Source: [scenario2.c](scenario2.c)

**Expected:** at most three threads hold a connection at once, and the others wait for a release.

**Observed:**

```
Thread 3 acquired DB connection.
Thread 1 acquired DB connection.
Thread 2 acquired DB connection.
Thread 3 releasing DB connection.
Thread 1 releasing DB connection.
Thread 2 releasing DB connection.
Thread 4 acquired DB connection.
Thread 5 acquired DB connection.
Thread 4 releasing DB connection.
Thread 5 releasing DB connection.
```

## Discussion questions

### 1. What if Thread A crashes while holding the mutex?

A fault such as a segmentation fault normally ends the whole process, including Thread B. If only Thread A exits (for example with `pthread_exit`) without unlocking, a normal mutex stays locked. Thread B then blocks forever and `main` never returns from joining it. This resembles deadlock because a thread waits for a resource that will never be released, although there is no circular wait. A robust mutex (`PTHREAD_MUTEX_ROBUST`) lets the next thread detect that the owner died and recover.

### 2. Does a mutex increase or decrease parallelism?

It decreases it. Only one thread can be in the critical section, so others must wait even if a CPU core is free. Locking and waking threads also adds overhead. In Scenario 1 almost all the work is in the critical section, so extra cores give little benefit.

### 3. How does a mutex differ from a semaphore?

A mutex has one holder at a time and must be unlocked by the thread that locked it. A semaphore is a counter that can admit several threads, and any thread may signal it. With a mutex in Scenario 2, only one client could use the database at a time, taking about 10 seconds instead of about 6.

## Learning outcomes

- I can explain why `+=` on shared data is unsafe without synchronization.
- I can create, join and compile POSIX threads.
- I can protect a critical section with a mutex.
- I understand how a counting semaphore limits access to a resource pool.
- I can describe the trade-off between safety and parallelism.

## Conclusion

Shared memory needs controlled access. In Question 2, unsynchronized threads lost most of their log entries, while the mutex version of the bank program gave the correct balance. A mutex suits exclusive access and a counting semaphore suits a limited pool of identical resources. Both add waiting, so they should cover only the code that needs protection.
