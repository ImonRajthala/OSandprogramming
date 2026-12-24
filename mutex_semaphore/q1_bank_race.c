#include <stdio.h>
#include <pthread.h>
int bank_balance = 1000;
void* depositor(void* a) { for (int i = 0; i < 100000; i++) bank_balance += 10; return NULL; }
void* withdrawer(void* a) { for (int i = 0; i < 100000; i++) bank_balance -= 10; return NULL; }
int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, depositor, NULL);
    pthread_create(&t2, NULL, withdrawer, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Final Balance: %d\n", bank_balance);
    return 0;
}
