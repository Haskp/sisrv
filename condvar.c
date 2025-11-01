/* condvar.c — производитель/потребитель через условные переменные (pthread_cond) */
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE 5
int buffer[BUF_SIZE];                 // буфер фиксированного размера
int count=0, in=0, out=0;             // текущее число элементов и индексы
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; // защищает состояние буфера
pthread_cond_t can_produce = PTHREAD_COND_INITIALIZER; // сигнал «можно класть»
pthread_cond_t can_consume = PTHREAD_COND_INITIALIZER; // сигнал «можно брать»

void *producer(void *arg) {
    for (int i=0;i<12;i++) {           // меньше итераций — быстрее демонстрация
        pthread_mutex_lock(&m);        // критическая секция: работаем с буфером
        while (count == BUF_SIZE)      // буфер полон — ждём сигнала
            pthread_cond_wait(&can_produce, &m);
        buffer[in] = i;                // кладём элемент
        in=(in+1)%BUF_SIZE;            // продвигаем индекс
        count++;                       // увеличиваем счётчик элементов
        printf("P produced %d (count=%d)\n", i, count);
        pthread_cond_signal(&can_consume); // разбудим потребителя
        pthread_mutex_unlock(&m);
        usleep(80000);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i=0;i<12;i++) {           // столько же, сколько у производителя
        pthread_mutex_lock(&m);
        while (count == 0)             // буфер пуст — ждём сигнал
            pthread_cond_wait(&can_consume, &m);
        int v = buffer[out];           // берём элемент
        out=(out+1)%BUF_SIZE;          // продвигаем индекс
        count--;                       // уменьшаем счётчик
        printf("C consumed %d (count=%d)\n", v, count);
        pthread_cond_signal(&can_produce); // разбудим производителя
        pthread_mutex_unlock(&m);
        usleep(100000);
    }
    return NULL;
}

int main(void) {
    pthread_t p,c;
    pthread_create(&p,NULL,producer,NULL); // запускаем потоки
    pthread_create(&c,NULL,consumer,NULL);
    pthread_join(p,NULL);                 // ждём завершения
    pthread_join(c,NULL);
    pthread_mutex_destroy(&m);            // освобождаем примитивы синхронизации
    pthread_cond_destroy(&can_produce);
    pthread_cond_destroy(&can_consume);
    return 0;
}
