#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>

int main(){
	int sockfd;
	struct sockaddr_in server_addr;
	char buffer[1024]={0};
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	if(sockfd<0){
		perror("Socket coneection failed");
		exit(EXIT_FAILURE);
	}
	printf("Socket created suucessfully\n");

	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(8080);
//	server_addr.sin_addr.s_addr=inet_addr("192.168.10.94");
	server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
	if(connect(sockfd,(struct sockaddr*)&server_addr,sizeof(server_addr))<0){
		perror("Connect failed");
		close(sockfd);
		exit(EXIT_FAILURE);
	}
	printf("Connected to server");
	const char *message="HEllo from client";
	send(sockfd,message,strlen(message),0);

	int bytes_received=recv(sockfd,buffer,sizeof(buffer),0);
	if(bytes_received>0){
		printf("Received from server %s\n",buffer);
	}
	close(sockfd);
	return 0;
}
