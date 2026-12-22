
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>

#define ITERATIONS 100000

volatile int bank_balance = 1000;

void *depositor(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        int reg = bank_balance;    /* 1. load */
        reg = reg + 10;            /* 2. modify */
        if (i % 1000 == 0)
            sched_yield();         /* invite a context switch */
            bank_balance = reg;        /* 3. store */
    }
    return NULL;
}

void *withdrawer(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        int reg = bank_balance;    /* 1. load */
        reg = reg - 10;            /* 2. modify */
        if (i % 1000 == 0)
            sched_yield();         /* invite a context switch */
            bank_balance = reg;        /* 3. store */
    }
    return NULL;
}

int main(void)
{
    pthread_t a, b;

    if (pthread_create(&a, NULL, depositor, NULL) != 0 ||
        pthread_create(&b, NULL, withdrawer, NULL) != 0) {
        fprintf(stderr, "pthread_create failed\n");
    return EXIT_FAILURE;
        }
        pthread_join(a, NULL);
        pthread_join(b, NULL);

        printf("Final balance: %d (expected 1000)\n", bank_balance);
        return 0;
}
