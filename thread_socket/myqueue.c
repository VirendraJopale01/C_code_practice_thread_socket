#include "myqueue.h"
#include<stdlib.h>

node_t* head=NULL;
node_t* tail=NULL;

void enqueue(int *client_socket,int priority){
	node_t *newnode=(node_t*)malloc(sizeof(node_t));
	newnode->client_socket=client_socket;
	newnode->priority=priority;
	newnode->next=NULL;
	
	if(head==NULL || priority>head->priority){
	newnode->next=head;
		head=newnode;
	}else{
		node_t* currNode=head;
		while(currNode->next && currNode->next->priority>=priority){
			currNode=currNode->next;
		}
		newnode->next=currNode->next;
		currNode->next=newnode;
	}
}

int* dequeue(){
	if(head==NULL){
		return NULL;
	}
	else{
		int *res=head->client_socket;
		node_t *temp=head;
		head=head->next;
		if(head==NULL){ tail=NULL;}
		free(temp);
		 return res;
	}
}
