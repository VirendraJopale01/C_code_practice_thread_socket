#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<string.h>
#include<poll.h>
#include<netinet/in.h>

#define MAX_CLIENT 10
#define PORT 8080
#define BUFFER_SIZE 1024
int main(){

    int serverfd,clientfd;
    struct sockaddr_in server_addr,client_addr;
    struct pollfd fds[MAX_CLIENT];
 	socklen_t addrlen=sizeof(client_addr);
	int nfds=1;
	
    
	 char buffer[BUFFER_SIZE];
	memset(buffer,0,sizeof(buffer));

	serverfd=socket(AF_INET,SOCK_STREAM,0);
	setsockopt(serverfd,SOL_SOCKET,SO_REUSEADDR,&(int){1},sizeof(int));
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(PORT);
	server_addr.sin_addr.s_addr=INADDR_ANY;

	bind(serverfd,(struct sockaddr *)&server_addr,sizeof(server_addr));
	listen(serverfd,MAX_CLIENT);

	fds[0].fd=serverfd;
	fds[0].events=POLLIN;
	printf("Server started on PORT %d \n",PORT);

	while(1){
		int activity=poll(fds,nfds,-1);

		if(activity<0){
			perror("Poll error");
			break;
		}
		if(fds[0].revents && POLLIN){
			clientfd=accept(serverfd,(struct sockaddr*)&client_addr,&addrlen);
			if (clientfd < 0) {
			            perror("Accept failed");
			            continue;
			        }
			
			printf("New Client connected: %d\n",clientfd);

			if(nfds<MAX_CLIENT){
				fds[nfds].fd=clientfd;
				fds[nfds].events=POLLIN;
				nfds++;
			}
		}
		for(int i=1;i<nfds;i++){
			if(fds[i].revents && POLLIN){
				int bytes=recv(fds[i].fd,buffer,sizeof(buffer),0);
				if(bytes<=0){
					printf("Client %d Disconnected\n",fds[i].fd);
					close(fds[i].fd);

					fds[i]=fds[nfds-1];
					nfds--;
					i--;
				}
				else{
					buffer[bytes]=0;
					printf("Client %d sent: %s\n",fds[i].fd,buffer);
					send(fds[i].fd,buffer,bytes,0);
				}
			}
		}
	}
	close(serverfd);
	return 0;
}
