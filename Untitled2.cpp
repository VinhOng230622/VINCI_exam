#include <iostream>
#include <vector>
using namespace std;

class Player()
{
      protected:
             string name;
             string club;
             int yearold;
      public:
             Player(string name, string club, int yearold ) : name(na), club(cl), yearold(ye){}
             virtual void showInfo() = 0; // Pure virtual => abstract class
             virtual ~Player() {} 
}



int main()
{
    
    return 0;
}
