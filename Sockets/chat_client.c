#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int sock = 0;

void *receive_handler(void *arg) {
    char buffer[BUFFER_SIZE];
    while (1) {
        int valread = read(sock, buffer, BUFFER_SIZE - 1);
        if (valread > 0) {
            buffer[valread] = '\0';
            printf(">> %s", buffer);
        }
    }
    return NULL;
}

int main() {
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    pthread_t recv_thread;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    printf("Socket strted\n");
   // inet_pton(AF_INET, "192.168.10.142", &serv_addr.sin_addr);
    serv_addr.sin_addr.s_addr=inet_addr("192.168.10.142");
    connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    printf("Connected to chatroom. Type messages below:\n");

    pthread_create(&recv_thread, NULL, receive_handler, NULL);
   const char* msg ="Hii chatroom";
//   send(sock,msg,strlen(msg),0);
    while (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
	printf("Client Sendinf %s:" ,buffer);
        send(sock, buffer, strlen(buffer), 0);
    }

    close(sock);
    return 0;
}

