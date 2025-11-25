#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main(){
	int sockfd;
	char buffer[BUFFER_SIZE]="Hello from cliient";
	struct sockaddr_in server_addr;

	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	if(sockfd<0){
		exit(1);
		
	}
	memset(&server_addr,0,sizeof(server_addr));
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(PORT);
	server_addr.sin_addr.s_addr=inet_addr(SERVER_IP);
	sendto(sockfd,buffer,strlen(buffer),0,(const struct sockaddr *)&server_addr,sizeof(server_addr));
	printf("Msg send to server");
	close(sockfd);
	return 0;
	
}
