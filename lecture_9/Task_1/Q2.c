#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define THREADS 3
#define WRITES 5

char log_buffer[50];
volatile int log_index = 0;

void *logger(void *arg)
{
    char id = *(char *)arg;
    for (int i = 0; i < WRITES; i++) {
        int slot = log_index;     /* 1. read the index */
        usleep(100);              /* widen the race window */
        log_buffer[slot] = id;    /* 2. write the ID */
        log_index = slot + 1;     /* 3. store the new index */
    }
    return NULL;
}

int main(void)
{
    pthread_t t[THREADS];
    char ids[THREADS] = {'1', '2', '3'};

    for (int i = 0; i < THREADS; i++) {
        if (pthread_create(&t[i], NULL, logger, &ids[i]) != 0) {
            fprintf(stderr, "pthread_create failed\n");
            return EXIT_FAILURE;
        }
    }
    for (int i = 0; i < THREADS; i++)
        pthread_join(t[i], NULL);

    printf("Log buffer: %s\n", log_buffer);
    printf("Final log_index: %d (expected %d)\n", log_index, THREADS * WRITES);
    return 0;
}
