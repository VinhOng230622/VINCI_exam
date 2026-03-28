#include <iostream>
using namespace std;

int findmax(int a , int b)
{
    int max = (a > b) ? a :  b ; 
    return max;
}
int main() 
{

    int n;
    cout <<"Nhap vao so luong phan tu mang : " <<"\t " <<endl ;
    cin >>n;
    cout <<"\n"<<endl;
    int* arr = new int[n];
    for(int i = 0 ; i < n ; i++)
    {
        cout <<"Nhap gia tri pha tu thu " << i+1 <<endl ;
        cin >>arr[i] ;
        cout <<"\n"<<endl;
    }
    cout << "Cac gia tri trong mang: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << "\n Gia tri max trong mang: ";
    int maxval = arr[0];
    for(int i = 0 ; i < n ; i++)
    
    {
         maxval=findmax(maxval, arr[i+1]);
    }
    cout <<maxval << endl;
    
}