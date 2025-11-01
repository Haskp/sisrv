/* scenario_1.c
   Демонстрация «инверсии приоритетов»:
   high-поток ждёт мьютекс, который удерживает low-поток,
   а medium-поток активно работает и вытесняет low, не давая ему освободить мьютекс.
*/
#define _GNU_SOURCE
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sched.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; // общий мьютекс

void *low(void *arg) {
    pthread_mutex_lock(&m);            // low захватывает мьютекс
    printf("[low] locked mutex, working...\n");
    sleep(1);                          
    printf("[low] done, unlocking\n");
    pthread_mutex_unlock(&m);          // освобождает мьютекс
    return NULL;
}

void *medium(void *arg) {
    sleep(1);                           // даём low успеть залочить мьютекс
    printf("[medium] running busy loop (preempts low)\n");
    for (volatile long i=0;i<20000000L;i++); // активная работа (уменьшена, но заметна)
    printf("[medium] done\n");
    return NULL;
}

void *high(void *arg) {
    sleep(2);                           // стартуем после начала medium
    printf("[high] trying to lock mutex\n");
    pthread_mutex_lock(&m);             // ждём, пока low освободит мьютекс
    printf("[high] acquired mutex\n");
    pthread_mutex_unlock(&m);
    return NULL;
}

int main(void) {
    pthread_t L,M,H;
    pthread_create(&L,NULL,low,NULL);   // запускаем low
    sleep(0);                           // даём планировщику стартовать low
    pthread_create(&M,NULL,medium,NULL);// запускаем medium
    pthread_create(&H,NULL,high,NULL);  // запускаем high
    pthread_join(L,NULL);
    pthread_join(M,NULL);
    pthread_join(H,NULL);
    return 0;
}
