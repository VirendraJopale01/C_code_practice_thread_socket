#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define NUM_CLIENTS 20

int main() {
    for (int i = 0; i < NUM_CLIENTS; ++i) {
        pid_t pid = fork();
        if (pid == 0) { // Child process
            int sock = socket(AF_INET, SOCK_STREAM, 0);
            struct sockaddr_in server_addr = {0};
            server_addr.sin_family = AF_INET;
            server_addr.sin_port = htons(8082);
            inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
            connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
            char request[] = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
            write(sock, request, strlen(request));
            char buf[1024];
            int n = read(sock, buf, sizeof(buf)-1);
            buf[(n>0)?n:0] = '\0';
            printf("Client %d got:\n%s\n", i, buf);
            close(sock);
            exit(0);
        }
    }
    for (int i = 0; i < NUM_CLIENTS; ++i) wait(NULL);
    return 0;
}

