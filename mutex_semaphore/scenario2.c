#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
sem_t db_pool;
void* db_client(void* arg) {
    int id = *(int*)arg;
    sem_wait(&db_pool);
    printf("Thread %d acquired DB connection.\n", id);
    sleep(2);
    printf("Thread %d releasing DB connection.\n", id);
    sem_post(&db_pool);
    return NULL;
}
int main() {
    sem_init(&db_pool, 0, 3);
    pthread_t t[5];
    int ids[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) pthread_create(&t[i], NULL, db_client, &ids[i]);
    for (int i = 0; i < 5; i++) pthread_join(t[i], NULL);
    sem_destroy(&db_pool);
    return 0;
}
