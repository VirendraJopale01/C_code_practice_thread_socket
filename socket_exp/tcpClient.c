#include "common.c"

int main()
{
	struct sockaddr_in serveraddr;
	int clientfd;
	const char buffer[1024]={0};

	clientfd=socket(AF_INET,SOCK_STREAM,0);
	if(clientfd<0){
		err_n_die("socket error");
	}

	serveraddr.sin_family=AF_INET;
	serveraddr.sin_addr.s_addr=htonl(INADDR_ANY);
	serveraddr.sin_port=htons(SERVER_PORT);

	if(connect(clientfd,(SA*)&serveraddr,sizeof(serveraddr))<0){
		err_n_die("Not connected");
	}
	printf("Connected to server");
	close(clientfd);
}
