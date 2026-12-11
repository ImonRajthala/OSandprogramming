# Lab 6: Process Creation, Execution and Synchronization

**Course:** Programming and Operating Systems
**Topic:** `fork()`, parallel execution, `wait()` synchronization

## Files

| File | Description |
|------|-------------|
| `process_approach.c` | C program that forks three child processes to compute sums in parallel |
| `output.txt` | Sample output from one run of the program |
| `lab_report.md` | Write-up with explanation, analysis and answers |
| `README.md` | This file |

## How to compile and run (WSL / Linux)

```bash
gcc process_approach.c -o process_approach
./process_approach
```

If gcc is missing:

```bash
sudo apt update && sudo apt install -y build-essential
```

## What the program does

The parent process calls `fork()` three times. Each child computes one addition and exits:

- Child 1: 10 + 5 = 15
- Child 2: 50 + 25 = 75
- Child 3: 100 + 200 = 300

The parent calls `wait(NULL)` three times, so the final message prints only after all children have finished.

## Key concepts

- Process creation with `fork()`
- Asynchronous execution decided by the CPU scheduler
- Memory isolation between parent and child
- Synchronization with `wait()`
