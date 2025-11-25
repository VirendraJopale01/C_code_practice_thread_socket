#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(){
	int sockfd;
	struct sockaddr_in server_addr,client_addr;
	char buffer[BUFFER_SIZE];
	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	if(sockfd<0){
		printf("Error\n");
		exit(1);
	}
	memset(&server_addr,0,sizeof(server_addr));
	memset(&client_addr,0,sizeof(client_addr));

	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(PORT);
	server_addr.sin_addr.s_addr=INADDR_ANY;

	if(bind(sockfd,(const struct sockaddr *)&server_addr,sizeof(server_addr))){
		perror("Bind failed");
		close(sockfd);
		exit(1);
	}
	socklen_t len=sizeof(client_addr);
	int n=recvfrom(sockfd,buffer,BUFFER_SIZE,0,(struct sockaddr *)&client_addr,&len);
	buffer[n]='\0';
	printf("CLient says %s\n",buffer);
	close(sockfd);
	return 0;
}
