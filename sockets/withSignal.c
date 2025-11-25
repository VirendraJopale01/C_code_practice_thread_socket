#include<stdio.h>
#include<signal.h>
#include<stdbool.h>
#include<unistd.h>

bool sigarrives=false;

void handler(int sig){
	if(sig==SIGINT){
		sigarrives=true;
	}
}
int main(){
	printf("Waiting, Pres Ctrl-C to move\n");
	signal(SIGINT,handler);
	while(!sigarrives){}
	printf("Ok move on\n");
}
