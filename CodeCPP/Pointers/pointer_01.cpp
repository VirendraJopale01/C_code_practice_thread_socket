
#include <iostream>
using namespace std;
int main() {
    cout << "Starting:"<<endl;
    int a=232;
    int *p1=&a;
    int * p2=p1;
    int b=12;
    *p2=b;
    cout<<"a"<<a<<endl<< "*p1 "<<*p1<<endl<<"p1"<<p1<<endl;
        cout<<"*p1"<<*p1<<" p1 "<<p1<<endl;

   cout<<*p2<<" "<<endl; 
    return 0;
}

