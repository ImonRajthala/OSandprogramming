# Lab 6 Report: Process Creation, Execution and Synchronization

## 1. Introduction

This lab covers the lifecycle of a process: creation, execution control and termination. Task 1 uses the fork() system call to split one parent process into several independently running child processes.

## 2. Task 1: Multi-Processing and Parallel Execution

### Objective

To observe how a parent process creates multiple child processes that run in parallel, and to understand asynchronous execution and resource duplication.

### How the program works

1. The parent prints a starting message.
2. It calls fork() three times. Each call creates a child process that is a copy of the caller.
3. In each child, fork() returns 0. The child enters its if block, runs calculate_sum(), prints its result and exits with return 0.
4. In the parent, fork() returns the child's PID (non-zero), so the parent skips the if block and moves on to the next fork().
5. The parent calls wait(NULL) three times, once per child, and then prints the final message.

### Compile and run

    gcc process_approach.c -o process_approach
    ./process_approach

### Output

The output of my run is saved in output.txt. Example:

    [Parent Process] Forking children to perform parallel calculations...

    [Child Process 1] Math: 10 + 5 = 15
    [Child Process 2] Math: 50 + 25 = 75
    [Child Process 3] Math: 100 + 200 = 300

    [Parent Process] All children finished their work. Exiting.

The order of the three child lines can differ between runs.

### Analysis

**Memory isolation.** After fork(), the child has its own copy of the parent's address space. Each child's return 0 ends it immediately, so it never reaches the later fork() calls. This means exactly three children exist.

**Synchronization.** The three wait(NULL) calls make the parent block until each child has terminated. This guarantees the final message is printed last, and it lets the parent collect each child's exit status so no zombie processes remain.

## 3. Student Observation Questions

**Q1. Does the completion output of Child 1, Child 2 and Child 3 always print in strict numerical order? Explain how the OS CPU scheduler handles parallel processes asynchronously.**

**Answer:** No, the output is not guaranteed to be in the order 1, 2, 3. Once fork() creates a child, the child and the parent are separate processes, and the operating system's CPU scheduler decides which one runs and when.

The scheduler's choice depends on:

- the current system load and other running processes,
- how many CPU cores are available,
- process priorities and time slices,
- the exact moment each process becomes ready to run.

On a multi-core system the children can run truly in parallel, so whichever finishes its printf first appears first. On a single core, the scheduler switches between processes using time slices, and the order depends on when each process gets the CPU. Because this is non-deterministic, the order can change from run to run, even though short programs like this often look ordered.

The only ordering the program guarantees is that the parent's final message comes after all children finish, because of the wait(NULL) calls. The order among the children is not controlled.

## 4. Conclusion

This lab showed how fork() duplicates a process, how child processes execute asynchronously under the CPU scheduler, and how wait() lets a parent synchronize with its children. Each process has its own isolated memory, and the parent can coordinate and clean up its children without affecting the stability of the whole program.
