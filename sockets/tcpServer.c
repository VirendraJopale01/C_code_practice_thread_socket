#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main(){

   int serverfd,clientfd;
   struct sockaddr_in server_addr,client_addr;
   socklen_t client_len;

   serverfd=socket(AF_INET,SOCK_STREAM,0);
   if(serverfd<0){
   	perror("Socket not connected");
   	exit(EXIT_FAILURE);
   }
   printf("Successful created");
   server_addr.sin_family=AF_INET;
   server_addr.sin_port=htons(8080);
   server_addr.sin_addr.s_addr=INADDR_ANY;
   if(bind(serverfd,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
   	perror("Failed to connected");
   	close(serverfd);
   	exit(EXIT_FAILURE);
   }
   printf("Connected success\n");

   if(listen(serverfd,100)<0){
   		perror("Failed to connected");
   	close(serverfd);
   	exit(EXIT_FAILURE);
   }
    printf("Listening on port 8080..\n");
    while(1){
    	
    
    client_len=sizeof(client_addr);
    clientfd=accept(serverfd,(struct sockaddr *)&client_addr,&client_len);
     if(clientfd<0){
 	perror("Accept failed");
 	close(serverfd);
 	exit(EXIT_FAILURE);
 }
 printf("Client connected\n");
   char buffer[1024]={0};

   memset(buffer,0,sizeof(buffer));

   int byte_read=read(clientfd,buffer,sizeof(buffer)-1);
   if(byte_read>0){
   	printf("Msg from client is %s",buffer);
   }
   }
   const char* msg="HEllo from server";
   send(clientfd,msg,strlen(msg),0);
   close(clientfd);
   close(serverfd);
   
	return 0;
}
