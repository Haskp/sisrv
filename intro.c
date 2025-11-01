/*  потоки pthreads */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *worker(void *arg) {
    int id = (int)(long)arg;          // передаём маленькое целое через (void*)
    printf("thread %d says hi\n", id);
    return NULL;                      // поток завершён
}

int main(void) {
    const int N = 2;                  // число потоков
    pthread_t th[N];
    for (long i = 0; i < N; ++i) {    // создаём N потоков
        if (pthread_create(&th[i], NULL, worker, (void*)i) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }
    for (int i = 0; i < N; ++i) pthread_join(th[i], NULL); // ждём завершения
    printf("done\n");
    return 0;
}
