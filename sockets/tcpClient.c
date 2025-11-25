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
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	if(sockfd<0){
		perror("Socket not created");
		exit(EXIT_FAILURE);
	}
	printf("Socket created\n");
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(8090);
	server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
	if(connect(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
		perror("Failed to connect");
		close(sockfd);
		exit(EXIT_FAILURE);
	}
	printf("Connected Successfilly\n");
	const char* msg="HEllo from client";
	char buffer[1024]={0};
	send(sockfd,msg,strlen(msg),0);
	int byte_reci=recv(sockfd,buffer,sizeof(buffer),0);
	if(byte_reci>0){
		printf("Recieved msg from server %s",buffer);
	}
	close(sockfd);
	return 0;
}
