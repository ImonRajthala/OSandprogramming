# Answers

## Question 1: Bank account

Code: `Q1.c`. The final balance is usually not 1000, because the two threads overwrite each other's updates.

## Question 2: Log buffer

Code: `Q2.c`. `log_index` ends below 15 and entries are lost, because threads read the same index and write to the same slot.

## Discussion

### 1. Why would fork() not have these race conditions?

Threads of one process share a single address space, including the data section, so
`bank_balance`, `log_buffer` and `log_index` are the same memory for every thread.

`fork()` creates a new process with its own address space. The child starts with a copy of
the parent's variables (usually implemented with copy-on-write). When either process writes,
it changes only its own copy, so they cannot overwrite each other's updates.

This does not mean the program would give the combined result:

- Q1: a depositor child would end with 1001000 and a withdrawer child with -999000 in their
  own copies. The parent would still print 1000, only because its copy was never changed.
- Q2: each child would fill its own buffer. The parent's buffer would stay empty and its
  `log_index` would stay 0.

To share the results, processes need IPC such as pipes or shared memory. With shared memory,
race conditions can occur again.

### 2. The three CPU steps, and registers

`bank_balance++` (here `+= 10` or `-= 10`) is conceptually:

1. **Load** the value from memory into a register.
2. **Modify** the value in the register.
3. **Store** the register back to memory.

Example of a lost update, starting at 1000:

| Step | Thread A | Thread B | Memory |
|------|----------|----------|--------|
| 1 | loads 1000 | | 1000 |
| 2 | register = 1010 | | 1000 |
| 3 | *context switch* | loads 1000 | 1000 |
| 4 | | register = 990 | 1000 |
| 5 | | stores 990 | 990 |
| 6 | stores 1010 | | 1010 |

The correct result is 1000, but B's withdrawal is lost.

**Correction to the question's premise:** threads do **not** share registers. Each thread has
its own program counter, register set and stack. Threads share code, data and OS resources
such as open files. On a context switch, the OS saves one thread's registers and restores
the other's. Thread A therefore resumes with its old value 1010 still in its register,
unaware that memory has changed. The race comes from **shared memory combined with private
register copies**.
