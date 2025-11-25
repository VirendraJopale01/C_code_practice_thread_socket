#include<stdio.h>
#include<signal.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>
#include<stdbool.h>
volatile bool done=false;
void * tfun(void * args){
	sleep(1);
	done=true;
	return NULL;
}

int main(){
	pthread_t t1;
	pthread_create(&t1,NULL,tfun,NULL);
  printf("Waiting..\n");
	while(!done){
		}
	printf("Ok , DOne \n");
	return 0;
}
