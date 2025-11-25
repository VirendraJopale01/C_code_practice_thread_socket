#include<stdio.h>
#include "myqueue.c"

int main(){

int client1 = 10;
    int client2 = 20;
    int client3=102;
    enqueue(&client1, 1);
    enqueue(&client2, 1);
  enqueue(&client3, 100);
    
    int* front = dequeue();
    
    printf("front data is %d\n", *front);
    
	return 0;
}
