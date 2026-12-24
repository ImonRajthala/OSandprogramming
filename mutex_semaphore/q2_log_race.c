#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

char log_buffer[50];
int log_index = 0;

void* logger(void* arg) {
    char id = *(char*)arg;
    for (int i = 0; i < 5; i++) {
        int current = log_index;    /* read */
        usleep(100);                /* widens the race window */
        log_buffer[current] = id;   /* write */
        log_index = current + 1;    /* increment */
    }
    return NULL;
}

int main() {
    pthread_t threads[3];
    char ids[3] = {'1', '2', '3'};

    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], NULL, logger, &ids[i]);
    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("Final log_index: %d (expected 15)\n", log_index);
    printf("Log buffer: %s\n", log_buffer);
    return 0;
}
