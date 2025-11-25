#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<pthread.h>
int clientfd;
void *reveive_thread(void * args){
	
	 char buffer[1024]={0};
	while(1){
		
	
   memset(buffer,0,sizeof(buffer));

   int byte_read=read(clientfd,buffer,sizeof(buffer)-1);
    if (byte_read <= 0) {
            printf("Client disconnected.\n");
            break;
        }
        printf("\nClient: %s\nYou: ", buffer);
        fflush(stdout);
   	}
   	return NULL;
}
void* send_thread(void *args){
	char reply[1024];
	while(1){
   printf("You: ");
   	        fflush(stdout);
   	        fgets(reply, sizeof(reply), stdin);
   	reply[strcspn(reply,"\n")]='\0';
   	send(clientfd, reply, strlen(reply), 0);
   	 if (strcmp(reply, "exit") == 0) break;
   	}
	return NULL;
}
int main(){

   int serverfd;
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
   
    	
    
    client_len=sizeof(client_addr);
    clientfd=accept(serverfd,(struct sockaddr *)&client_addr,&client_len);
     if(clientfd<0){
 		perror("Accept failed");
 		close(serverfd);
 		exit(EXIT_FAILURE);
 	}
	 printf("Client connected\n");
  
   pthread_t t_recv, t_send;
       pthread_create(&t_recv, NULL, reveive_thread, NULL);
       pthread_create(&t_send, NULL, send_thread, NULL);
   
       pthread_join(t_send, NULL); 
   

             close(clientfd);
             
   
  
 
   close(serverfd);
   
	return 0;
}

