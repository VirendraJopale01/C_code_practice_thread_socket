#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<pthread.h>
#include<signal.h>
#include "myqueue.h"
#include "myqueue.c"
#define THREAD_POOL_SIZE 20

pthread_t thread_pool[THREAD_POOL_SIZE];

pthread_cond_t queue_cond=PTHREAD_COND_INITIALIZER;
pthread_mutex_t que_mutex=PTHREAD_MUTEX_INITIALIZER;

volatile sig_atomic_t keep_run=1;

void handle_sigint(int sig){
	keep_run=0;
	printf("\nServer shutting down gracefully...\n");
}

void* handle_Connection(void* pclient){
	int client_s=*(int*) pclient;
	free(pclient);

	char buffer[1024]={0};
	memset(buffer,0,sizeof(buffer));
	 int byte_read=read(client_s,buffer,sizeof(buffer)-1);
	   
	   if(byte_read>0){
	   	   	printf("Msg from client is %s\n",buffer);
	   	   	fflush(stdout);
	   	   }
	   	    sleep(5);
	const char* msg="HEllo from server";
	   send(client_s,msg,strlen(msg),0);
	  
	   
	   
   close(client_s);
   return NULL;
}
void * worker_thread(void *args){
while(keep_run){
	int *pclient;
	pthread_mutex_lock(&que_mutex);
	while((pclient=dequeue())==NULL && keep_run){
	   pthread_cond_wait(&queue_cond,&que_mutex);
	   
	}
	pthread_mutex_unlock(&que_mutex);
	if(!keep_run) break;
	if(pclient!=NULL){
			handle_Connection(pclient);
	}
}
 return NULL;	
}
int main(){

   int serverfd,clientfd;
   struct sockaddr_in server_addr,client_addr;
   socklen_t client_len;

   signal(SIGINT,handle_sigint);
   signal(SIGTERM,handle_sigint);
   
 for(int i=0;i<THREAD_POOL_SIZE;i++){
   	pthread_create(&thread_pool[i],NULL,worker_thread,NULL);
   }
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
    while(keep_run){
    	
    
    client_len=sizeof(client_addr);
    clientfd=accept(serverfd,(struct sockaddr *)&client_addr,&client_len);
     if(clientfd<0){
 		perror("Accept failed");
 		close(serverfd);
 		exit(EXIT_FAILURE);
 	}
		 printf("Client connected\n");
   		int *p=(int*)malloc(sizeof(int));
   		*p=clientfd;
   		int priority;
   		int r = recv(clientfd, &priority, sizeof(priority), 0);
   		printf(" recv priority = %d \n", priority);
   		
   		pthread_mutex_lock(&que_mutex);
   		enqueue(p,priority);
   		pthread_cond_signal(&queue_cond);
   		pthread_mutex_unlock(&que_mutex);
   	//	handle_Connection(p);
   }
   
   close(serverfd);
   
	return 0;
}
