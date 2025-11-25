#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<pthread.h>
#define NUM_CLIENTS 60
void * client_thread(void *args){
   int *p=(int*)args;
   int id=*p;
   printf("Client %d\n", id);
   
   free(p);
	int sockfd;
	struct sockaddr_in server_addr;
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	if(sockfd<0){
		perror("Socket not created");
		exit(EXIT_FAILURE);
	}
	printf("Socket created\n");
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(8080);
	server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
	if(connect(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
		perror("Failed to connect");
		close(sockfd);
		exit(EXIT_FAILURE);
	}
	int priority = (id == 10 || id == 20) ? 100 : 1;
	send(sockfd, &priority, sizeof(priority), 0);
	printf("Connected Successfilly\n");
	 char msg[100]="Hello from client ";
	char num_str[10];
	sprintf(num_str,"%d",id);
	strcat(msg,num_str);
	char buffer[1024]={0};
	send(sockfd,msg,strlen(msg),0);
	int byte_reci=recv(sockfd,buffer,sizeof(buffer),0);
	if(byte_reci>0){
		printf("Recieved msg from server %s\n",buffer);
	}
	close(sockfd);
	return NULL;
}


int main(){
 pthread_t clients[NUM_CLIENTS];
 for(int i=0;i<NUM_CLIENTS;i++){
 int *p=(int*)malloc(sizeof(int));
 *p=i;
 	pthread_create(&clients[i],NULL,client_thread,p);
 }
 for (int i = 0; i < NUM_CLIENTS; ++i) {
         pthread_join(clients[i], NULL);
     }
	return 0;
}
