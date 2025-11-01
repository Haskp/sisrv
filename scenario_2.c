/* scenario_2.c: тот же сценарий, но с priority inheritance (наследование приоритетов)
   Здесь мьютекс настроен так, чтобы при блокировке high потока
   приоритет временно «поднялся» у low, удерживающего мьютекс,
   и он смог скорее его освободить. */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t m; // мьютекс с включённым PI

void *low(void *arg) {
    pthread_mutex_lock(&m);             // low захватывает мьютекс
    printf("[low] locked mutex, working...\n");
    sleep(1);                           
    printf("[low] done, unlocking\n");
    pthread_mutex_unlock(&m);
    return NULL;
}

void *medium(void *arg) {
    sleep(1);                            
    printf("[medium] running busy loop\n");
    for (volatile long i=0;i<20000000L;i++); 
    printf("[medium] done\n");
    return NULL;
}

void *high(void *arg) {
    sleep(2);                            // high пытается залочить после medium
    printf("[high] trying to lock mutex\n");
    pthread_mutex_lock(&m);
    printf("[high] acquired mutex\n");
    pthread_mutex_unlock(&m);
    return NULL;
}

int main(void) {
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT);
    pthread_mutex_init(&m, &attr);

    pthread_t L,M,H;
    pthread_create(&L,NULL,low,NULL);    // запускаем low, который возьмёт мьютекс
    pthread_create(&M,NULL,medium,NULL); 
    pthread_create(&H,NULL,high,NULL);   // запускаем high 
    pthread_join(L,NULL);
    pthread_join(M,NULL);
    pthread_join(H,NULL);

    pthread_mutex_destroy(&m);
    pthread_mutexattr_destroy(&attr);
    return 0;
}
