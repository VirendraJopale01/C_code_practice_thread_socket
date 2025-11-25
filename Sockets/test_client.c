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
        client_addr.sin_addr.s_addr=inet_addr("192.168.10.176");
//      socklen_t cl_len=sizeof(client_addr);
        if((connect(client,(struct sockaddr*)&client_addr,sizeof(client_addr)))<0){
        perror("Not connected");
        close(client);
        exit(1);
                }
	
	int priority=200;
	send(client,&priority,sizeof(priority),0);

        char BUFFER[1024];
     
        printf("Connected to server\n");
        const char * msg="Hello from server";
        send(client,msg,strlen(msg),0);
	int byte_rec=recv(client,BUFFER,sizeof(BUFFER),0);
	printf("Recieved msg %s\n",BUFFER);
        return 0;

}
