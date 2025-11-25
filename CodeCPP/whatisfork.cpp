#include<iostream>
#include<stdio.h>
#include<unistd.h>
using namespace std;
int main(){

cout<<"hii"<<endl;
int a= fork();
cout<<"I will be copy"<< a<<endl;

return 0;
}

