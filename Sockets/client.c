#include<stdlib.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<stdio.h>
#include<unistd.h>
#include<limits.h>
#include<string.h>
#include<arpa/inet.h>
int main()
{
	int client;
	struct sockaddr_in client_addr;

	client=socket(AF_INET,SOCK_STREAM,0);
	if(client<0){
	perror("Socket error\n");
	exit(1);
	}
	printf("Socket done\n");
	client_addr.sin_family=AF_INET;
	client_addr.sin_port=htons(8080);
	client_addr.sin_addr.s_addr=inet_addr("192.168.10.142");
//	socklen_t cl_len=sizeof(client_addr);
	if((connect(client,(struct sockaddr*)&client_addr,sizeof(client_addr)))<0){
	perror("Not connected");
	close(client);
	exit(1);
		}
//	FILE *fp;
//	fp=fopen("send.txt","r");
//	if(!fp){
//		printf("Error opeing file");
//		return -1;
//	}
	char BUFFER[1024];
	int byte_read;
//	while((byte_read=fread(BUFFER,sizeof(char),1024,fp))>0){
	send(client,BUFFER,byte_read,0);
//	}
//	fclose(fp);
	printf("Connected to server\n");
	const char * msg="Hello from server";
	send(client,msg,strlen(msg),0);
	return 0;

}
