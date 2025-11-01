/*  обработка сигналов и прерывание цикла */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

volatile sig_atomic_t stop = 0; // флаг завершения, безопасен в обработчике сигналов

void handler(int sig) {                // обработчик сигналов
    if (sig == SIGINT) {               // Ctrl-C —  остановить цикл
        printf("\nCaught SIGINT (Ctrl-C). Setting stop flag.\n");
        stop = 1;
    } else if (sig == SIGTERM) {      // запрос завершения — выход сразу
        printf("\nCaught SIGTERM. Exiting gracefully.\n");
        exit(0);
    } else if (sig == SIGUSR1) {
        printf("\nCaught SIGUSR1 (user signal 1).\n");
    } else if (sig == SIGUSR2) {
        printf("\nCaught SIGUSR2 (user signal 2).\n");
    } else {
        printf("\nCaught signal %d\n", sig);
    }
}

int main(void) {
    struct sigaction sa;               
    sa.sa_handler = handler;           //  обработчик
    sigemptyset(&sa.sa_mask);          // не блокируем доп. сигналы в обработчике
    sa.sa_flags = 0;                   // простая установка

    sigaction(SIGINT, &sa, NULL);      // Ctrl-C
    sigaction(SIGTERM, &sa, NULL);     // завершение
    sigaction(SIGUSR1, &sa, NULL);     
    sigaction(SIGUSR2, &sa, NULL);

    printf("PID=%d. Send signals: kill -SIGUSR1 %d, kill -SIGTERM %d\n", getpid(), getpid(), getpid());
    while (!stop) {                    // основной цикл
        printf("Running...\n");
        sleep(1);
    }
    printf("Stop flag set, exiting main loop.\n");
    return 0;
}
