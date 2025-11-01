/* semex.c — взаимодействие «производитель-потребитель» через семафоры */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUF_SIZE 5
int buffer[BUF_SIZE];                 // кольцевой буфер
int in=0,out=0;                       // индексы записи/чтения

sem_t empty, full;                    // empty — сколько свободных ячеек; full — сколько занято
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; // мьютекс защищает доступ к буферу

void *producer(void *arg) {
    for (int i=0;i<12;i++) {          // немного меньше итераций для быстроты
        sem_wait(&empty);              // ждём свободное место
        pthread_mutex_lock(&m);        // входим в критическую секцию
        buffer[in] = i;                // кладём элемент
        in = (in+1)%BUF_SIZE;          // двигаем индекс
        printf("Produced %d\n", i);
        pthread_mutex_unlock(&m);      // выходим из критической секции
        sem_post(&full);               // сигнал: стало больше занятых
        usleep(80000);                 // пауза короче
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i=0;i<12;i++) {          // столько же, сколько производитель
        sem_wait(&full);               // ждём, пока появится элемент
        pthread_mutex_lock(&m);        // входим в критическую секцию
        int v = buffer[out];           // берём элемент
        out = (out+1)%BUF_SIZE;        // двигаем индекс
        printf("Consumed %d\n", v);
        pthread_mutex_unlock(&m);      // выходим из критической секции
        sem_post(&empty);              // сигнал: стало больше свободных
        usleep(100000);
    }
    return NULL;
}

int main(void) {
    pthread_t p,c;
    sem_init(&empty, 0, BUF_SIZE);     // изначально все ячейки свободны
    sem_init(&full, 0, 0);            // занятых нет
    pthread_create(&p,NULL,producer,NULL);
    pthread_create(&c,NULL,consumer,NULL);
    pthread_join(p,NULL);
    pthread_join(c,NULL);
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&m);
    return 0;
}
