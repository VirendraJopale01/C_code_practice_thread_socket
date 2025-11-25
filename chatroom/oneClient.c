#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
int sockfd;
void *recv_thread(void *arg) {
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            printf("Server disconnected.\n");
            break;
        }
        printf("\nServer: %s\nYou: ", buffer);
        fflush(stdout);
    }
    return NULL;
}

void *send_thread(void *arg) {
    char msg[1024];
    while (1) {
        printf("You: ");
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = '\0';
        send(sockfd, msg, strlen(msg), 0);
        if (strcmp(msg, "exit") == 0) break;
    }
    return NULL;
}
int main(){
	
	struct sockaddr_in server_addr;
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	if(sockfd<0){
		perror("Socket not created");
		exit(EXIT_FAILURE);
	}
	printf("Socket created\n");
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(8080);
	server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
	if(connect(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
		perror("Failed to connect");
		close(sockfd);
		exit(EXIT_FAILURE);
	}
	printf("Connected Successfilly\n");
	pthread_t t_recv, t_send;
	    pthread_create(&t_recv, NULL, recv_thread, NULL);
	    pthread_create(&t_send, NULL, send_thread, NULL);
	
	    pthread_join(t_send, NULL);
	
	close(sockfd);
	return 0;
}
