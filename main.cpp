#include <cstdlib>
#include <iostream>

using namespace std;

int main(int argc, char *argv[])
{
    int x =10 ;
    int* ptr  = &x ;
    *ptr = 42 ;

    cout<<"Gia tri cua X : "<<&x<< endl; 

    return 0 ; 
}
