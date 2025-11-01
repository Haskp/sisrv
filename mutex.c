/* инкремент с мьютексом: гонкf данных */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; // инициализация мьютекса

void *inc(void *arg) {
    for (int i=0;i<1000000;i++) {
        pthread_mutex_lock(&m); // критическая секция
        counter++;
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

int main(void) {
    pthread_t a,b;
    if (pthread_create(&a,NULL,inc,NULL)!=0){perror("create");exit(1);} // старт потоков
    if (pthread_create(&b,NULL,inc,NULL)!=0){perror("create");exit(1);} 
    pthread_join(a,NULL);
    pthread_join(b,NULL);
    printf("counter=%d (ожидается 2000000)\n", counter); 
    pthread_mutex_destroy(&m); // освобождаем ресурсы
    return 0;
}
