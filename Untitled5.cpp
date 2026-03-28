#include <iostream>
#include <vector>
using namespace std;

class Player
{
      protected:
             string name;
             string club;
             int yearold;
      public:
             Player(string na, string cl, int ye) : name(na), club(cl), yearold(ye){}
             virtual void showInfo() = 0; 
             virtual ~Player() {} ;
};

class Messi : public Player

{
    private :
        string trophies;
    public :
        Messi(string na , string cl, int ye, string wc) : Player(na, cl ,ye), trophies(wc) {}
        void showInfo() override
        {
            cout<<"Messi have full name is : "<<name<<"  Club : "<<club<<"    YearOld : "<<yearold<<endl;
        }
        
};

void displayInfo(const vector<Player*>& player)
{
    for (Player* v : player)
    {
        v -> showInfo();
    }
}

int main()
{
    vector<Player*> goat;
    goat.push_back(new Messi("Lionel", "Inter Miami", 37, "World Cup"));
    cout<<"Hello world"<< endl;
    
    
    displayInfo(goat);

    // D?n b? nh?
    for (Player* v : goat) {
        delete v;
    }
    
    return 0;
}
