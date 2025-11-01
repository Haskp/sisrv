/*инкремент без защиты: демонстрируем гонку данных */
#include <stdio.h>
#include <pthread.h>

int counter = 0;

void *inc(void *arg) {
    for (int i=0;i<1000000;i++) counter++; // ++ без мьютекса: результат непредсказуем
    return NULL;
}
int main(void) {
    pthread_t a,b;
    pthread_create(&a,NULL,inc,NULL); // запускаем два потока
    pthread_create(&b,NULL,inc,NULL);
    pthread_join(a,NULL);
    pthread_join(b,NULL);
    printf("counter=%d (ожидается 2000000)\n", counter); // часто < 2000000
    return 0;
}
