#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<sys/select.h>

#define PORT 8080
#define BUFFERSIZE 1024
#define MAX_CL 10
int main(){

	int serverfd,clientfd[MAX_CL],new_socket;
	struct sockaddr_in server_addr;
	int max_sd,activity,addrlen,valread,sd;
	char buffer[BUFFERSIZE];
	socklen_t client_len;

	serverfd=socket(AF_INET,SOCK_STREAM,0);
	if(serverfd<0){
		perror("Server Not connected\n");
		exit(1);
	}
	printf("Server Created\n");

	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(PORT);
	server_addr.sin_addr.s_addr=INADDR_ANY;

	if((bind(serverfd,(struct sockaddr *)&server_addr,sizeof(server_addr)))<0){
		perror("Bind error\n");
		exit(1);
	}
	printf("Bind succesfully\n");
	fd_set readfds;

   for(int i=0;i<MAX_CL;i++){
   	 clientfd[i]=0;
   }
	client_len=sizeof(server_addr);
	listen(serverfd,3);
	printf("Chatroom server started at port %d\n",PORT);
   while(1){
   	FD_ZERO(&readfds);
   	FD_SET(serverfd,&readfds);
   	max_sd=serverfd;

   	for(int i=0;i<MAX_CL;i++){
   		sd=clientfd[i];
   		if(sd>0){
   			FD_SET(sd,&readfds);
   			if(sd>max_sd) max_sd=sd;
   		}
   	}
   	activity=select(max_sd+1,&readfds,NULL,NULL,NULL);

   	if(FD_ISSET(serverfd,&readfds)){
   		new_socket=accept(serverfd,(struct sockaddr*)&server_addr,&client_len);
   		printf("New connection %d\n",new_socket);

   		for(int i=0;i<MAX_CL;i++){
   			if(clientfd[i]==0){
   				clientfd[i]=new_socket;
   				break;
   			}
   		}
   	}
   	printf("Connection done\n");
   	for(int i=0;i<MAX_CL;i++){
   		sd=clientfd[i];
   	
   		if(FD_ISSET(sd,&readfds)){
   			valread=read(sd,buffer,BUFFERSIZE);
   			printf("Data from is ok! %d\n",valread);
   			if(valread==0){
   				getpeername(sd,(struct sockaddr*)&server_addr,&client_len);
   				printf("Client diconnected %s:%d\n",inet_ntoa(server_addr.sin_addr),ntohs(server_addr.sin_port));
   				close(sd);
   				clientfd[i]=0;
   			}
   			else{
   				buffer[valread]='\0';
   				printf("Recieved : %s",buffer);

   				for(int j=0;j<MAX_CL;j++){
   					if(clientfd[j]!=0 && clientfd[j]!=sd){
   						send(clientfd[j],buffer,strlen(buffer),0);
   					}
   				}
   			}
   		}
   	}
   }
	return 0;
}
