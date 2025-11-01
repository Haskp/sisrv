/* TCP менеджер
   Команды:
   - ALLOC        -> выделить ресурс, ответ: "OK" или "ERR no-res"
   - FREE <id>    -> освободить ресурс, ответ: "OK" или "ERR bad-id"
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8888
#define MAX_RES 10                     // общее количество ресурсов

int resources[MAX_RES];                // 0 — свободен, 1 — занят
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; // защищает таблицу ресурсов

void handle_client(int sock) {
    char buf[128];
    ssize_t r;
    while ((r = recv(sock, buf, sizeof(buf)-1, 0)) > 0) { // читаем запросы
        buf[r]=0;                                          // завершаем строку
        if (strncmp(buf,"ALLOC",5)==0) {                   // запрос ALLOC
            pthread_mutex_lock(&m);
            int id=-1;
            for (int i=0;i<MAX_RES;i++)                    
                if (!resources[i]) { resources[i]=1; id=i+1; break; }
            pthread_mutex_unlock(&m);
            if (id>0) snprintf(buf,sizeof(buf),"OK %d\n", id);
            else snprintf(buf,sizeof(buf),"ERR no-res\n");
            send(sock, buf, strlen(buf), 0);
        } else if (strncmp(buf,"FREE",4)==0) {             // запрос FREE <id>
            int id = atoi(buf+5);
            if (id>=1 && id<=MAX_RES) {
                pthread_mutex_lock(&m);
                resources[id-1]=0;                         // освобождаем
                pthread_mutex_unlock(&m);
                send(sock,"OK\n",3,0);
            } else send(sock,"ERR bad-id\n",11,0);
        } else {
            send(sock,"ERR unknown\n",12,0);               
        }
    }
    close(sock);                                           // закрываем соединение
}

int main(void) {
    int srv = socket(AF_INET, SOCK_STREAM, 0);             // создаём сокет
    if (srv<0) { perror("socket"); return 1; }
    int opt=1; setsockopt(srv,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    struct sockaddr_in addr = { .sin_family=AF_INET, .sin_port=htons(PORT), .sin_addr.s_addr=INADDR_ANY};
    if (bind(srv,(struct sockaddr*)&addr,sizeof(addr))<0){perror("bind");return 1;}
    listen(srv,5);
    printf("resmgr listening on %d\n", PORT);
    while (1) {
        int c = accept(srv,NULL,NULL);                     // ждём клиента
        if (c<0) { perror("accept"); continue; }
        if (!fork()) {                                     // дочерний процесс обслуживает клиента
            close(srv);
            handle_client(c);
            exit(0);
        }
        close(c);
    }
    return 0;
}
