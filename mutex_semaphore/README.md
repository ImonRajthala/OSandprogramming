# Thread Synchronization Lab (ST5004CEM)

C programs using POSIX threads to show race conditions and synchronization.

## Files
- `q2_log_race.c`: unsynchronized threads corrupting a shared log buffer
- `Lab_Report.pdf`: lab report with answers and screenshots

## Run
    gcc -O0 -pthread q2_log_race.c -o q2
    ./q2
