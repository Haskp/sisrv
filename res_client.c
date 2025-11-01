/* тестовый клиент к ресурсам  */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(void){
    int s = socket(AF_INET, SOCK_STREAM, 0);                              // создаём сокет
    struct sockaddr_in addr = { .sin_family=AF_INET, .sin_port=htons(8888), .sin_addr.s_addr=inet_addr("127.0.0.1") };
    if (connect(s,(struct sockaddr*)&addr,sizeof(addr))<0){perror("connect");return 1;}
    char buf[128];
    send(s,"ALLOC\n",6,0);                                              
    int r = recv(s,buf,sizeof(buf)-1,0);                                   
    if (r>0){
        buf[r]=0;
        printf("Server: %s",buf);
    }
    // парсинг: ожидаем ответ OK
    int id = -1;
    if (r>0 && strncmp(buf, "OK ", 3) == 0) {
        id = atoi(buf + 3);
    }
    if (id > 0) {
        char free_cmd[32];
        snprintf(free_cmd, sizeof(free_cmd), "FREE %d\n", id);           
        send(s, free_cmd, strlen(free_cmd), 0);
    } else {
        send(s, "FREE 1\n", 7, 0);
    }
    r = recv(s,buf,sizeof(buf)-1,0);
    if (r>0){buf[r]=0; printf("Server: %s",buf);}                        
    close(s);
    return 0;
}
