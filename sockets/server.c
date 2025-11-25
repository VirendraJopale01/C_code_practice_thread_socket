#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <limits.h> 
#include<pthread.h>
#include "myqueue.h"
#include "myqueue.c"

#define SERVERPORT 8080
#define BUFFSIZE 4096
#define SOCKETERROR (-1)
#define SERVER_BACKLOG 1
#define THREAD_POOL_SIZE 20

pthread_t thread_pool[THREAD_POOL_SIZE];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition_var=PTHREAD_COND_INITIALIZER;

void* handle_connection(void* p_client_socket) {
    int client_socket = *((int*)p_client_socket);
    free(p_client_socket);

    char buffer[BUFFSIZE];
    size_t bytes_read;
    int msgsize = 0;

    memset(buffer, 0, BUFFSIZE);

    while ((bytes_read = read(client_socket, buffer + msgsize, BUFFSIZE - msgsize - 1)) > 0) {
        msgsize += bytes_read;
        if (msgsize > BUFFSIZE - 1 || buffer[msgsize - 1] == '\n') break;
    }

    // Handle case where client disconnected without sending data
    if (msgsize == 0) {
        printf("Client disconnected without sending data.\n");
        close(client_socket);
        return NULL;
    }

    // Null-terminate safely
    buffer[msgsize] = '\0';  // Use msgsize not msgsize - 1

    // Remove trailing newline (if any)
    if (buffer[msgsize - 1] == '\n') {
        buffer[msgsize - 1] = '\0';
    }

    printf("REQ: %s\n", buffer);
    fflush(stdout);

    close(client_socket);
    printf("Connection closed.\n");
    return NULL;
}


void* thread_function(void* args){
	while(1){
	int *p_client;
	pthread_mutex_lock(&mutex);
	if((p_client=dequeue())==NULL){
		
		p_client=dequeue();
		pthread_cond_wait(&condition_var,&mutex);
	}	
		
		pthread_mutex_unlock(&mutex);
		if(p_client!=NULL){
			handle_connection(p_client);
		}
	}
}
int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
	
	for(int i=0;i<THREAD_POOL_SIZE;i++){
		
	
   pthread_create(&thread_pool[i],NULL,thread_function,NULL);
   }
    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == SOCKETERROR) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully.\n");

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVERPORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Bind successful.\n");

    // Listen for connections
    if (listen(server_fd, SERVER_BACKLOG) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", SERVERPORT);

    // Accept connections
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected.\n");
       // handle_connection(client_fd);
	//	pthread_t t;
		int *p=(int *)malloc(sizeof(int));
		*p=client_fd;
		pthread_mutex_lock(&mutex);
		enqueue(p);
		pthread_cond_signal(&condition_var);
		pthread_mutex_unlock(&mutex);
	//	pthread_create(&t,NULL,handle_connection,p);
	//	handle_connection(p);
	    }

    close(server_fd);
    return 0;
}
