#include <iostream>
#include <vector>

using namespace std ;

class Parallel
{
    

    public :
    int _canha;
    int _canhb;
    int _chieucaoh;
        Parallel(int canha, int canhb, int chieucaoh) : _canha(canha) , _canhb(canhb), _chieucaoh(chieucaoh) {}
        float chuvi()
        {
            return 2*(_canha*_canhb) ;
        }
        float dientich()
        {
            return  _canha*_chieucaoh;
        }
};

class Trapezoid
{
    

    public :
    int _canha;
    int _canhb;
    int _canhc;
    int _canhd;
    int _chieucaoh;
        Trapezoid(int canha, int canhb,int canhc, int canhd, int chieucaoh) : _canha(canha) , _canhb(canhb),_canhc(canhc), _canhd(canhd), _chieucaoh(chieucaoh) {}
        float chuvi()
        {
            return  _canha+_canhb+_canhc+_canhd ;
        }
        float dientich()
        {
            return  _chieucaoh*(_canha+_canhb)/2;
        }
};

class hinhthang
{

  
    public :
        Parallel** hinh1; 
        int soluong;
    
        hinhthang(int soluong)
        {
            this -> soluong = soluong;
            hinh1 = new  Parallel*[soluong];
        }
        void addhinh(int canha, int canhb, int chieucaoh)
        {
            for(int i = 0 ; i<soluong; i++)
            {
                hinh1[i] = new Parallel(canha,canhb,chieucaoh);
            }
        }
        
};

// class geometry
// {
//     private :
//         int _n;
//         int _i;
//     public : 
//         geometry(int n, int i) : _n(n), _i(i){};
// };


int main()
{
    int n;
    int i;
    // Parallel Parallel;
    // Trapezoid Trapezoid;
    cout<<"Nhap so hinh co tren mat phang : "<<endl;
    cin>> n; 
    cout<<"\n"<<endl;
    cout <<"Nhap so hinh binh hanh tren măt phang : "<<endl;
    cin>>i ;cout<<"\n"<<endl;
    cout <<"So hinh thang co tren mat phang la: " << n-i <<". \n "<<endl;
    hinhthang hinh1a(n-i);
    int manghinh[3];
    
    // cout<<"Nhap cac kich thuoc cua hinh bnh hanh : "<<endl;
    // cin>>Parallel._canha ; cout <<",  "<<endl;
    // cin>>Parallel._canhb ; cout <<",  "<<endl;
    // cin>>Parallel._chieucaoh; cout<<",  "<<endl;
    // cout<<"\n"<<endl;
    
    // cout <<"Nhap cac kich thuoc cua hinh thang : "<<endl;
    // cin>>Trapezoid._canha ; cout <<",  "<<endl;
    // cin>>Trapezoid._canhb ; cout <<",  "<<endl;
    // cin>>Trapezoid._canhc ; cout <<",  "<<endl;
    // cin>>Trapezoid._canhd ; cout <<",  "<<endl;    
    // cin>>Trapezoid._chieucaoh ; cout<<",  "<<endl;
    for(int count = 0; count<n-i; count++)
    {
        cout<<"Nhập các thông số cho hình thang :  "<<endl;
        cout<<"hinh so "<<count +1<<endl;
        cin>>manghinh[0] ;
        cout<<"\n"<<endl;
        cin>>manghinh[1];
        cout<<"\n"<<endl;
        cin>>manghinh[2];
        cout<<"\n"<<endl;
        
        hinh1a.addhinh( manghinh[0],manghinh[1], manghinh[2]);
        
    }
    
    float sum = hinh1a.hinh1[0].Parallel.chuvi  + hinh1a.hinh1[1].Parallel.chuvi;
    
    cout<<"tong chu vi cac hinh la : "<< sum<<endl;
    
    return 0 ;
}
