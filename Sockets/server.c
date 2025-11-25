#include<stdlib.h>
#include<sys/socket.h>
#include<stdio.h>
#include<netinet/in.h>
#include<unistd.h>
#include<limits.h>
#include<string.h>
#include<stdbool.h>
#include<arpa/inet.h>
int main(){

	int server,client;
	struct sockaddr_in server_addr,client_addr;
	socklen_t cl_len;

	server=socket(AF_INET,SOCK_STREAM,0);
	
	if(server<0){
	perror("Error creating server\n");
	exit(1);
	}
	printf("Socket Started\n");
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(8080);
	server_addr.sin_addr.s_addr=INADDR_ANY;
	if((bind(server,(struct sockaddr*)&server_addr,sizeof(server_addr)))<0){
		perror("Error in binding\n");
		exit(1);
	}
	printf("Socket Bind Succesfull\n");
		
	if(listen(server,5)<0){
	perror("server not listenting\n");
	close(server);
	exit(1);
	}	
	printf("Hello Listening on 8080\n");

	while(1){
	cl_len=sizeof(client_addr);
	client=accept(server,(struct sockaddr*)&client_addr,&cl_len);
	if(client<0){
	perror("Cant Connect Socket\n");
	continue;

	}
	printf("Client connected\n");
	char *cl_ip=inet_ntoa(client_addr.sin_addr);
	printf("Client ip is %s\n",cl_ip);
	}
	close(client);
	close(server);
	return 0;
}
