#include <iostream>
#include <vector>
using namespace std;
class animal {
    public:
        virtual ~animal(){}
        virtual void input() = 0;
        virtual void output() const = 0;


}  ;

class bird : public animal {
    private: 
        string _name;
        int _age;
        float _weight;
        float _wingspan;
        
    public:
        void input() override {
            cout << "Enter bird name: ";
            cin >> _name;
            cout << "Enter bird age: ";
            cin >> _age;
            cout << "Enter bird weight: ";
            cin >> _weight;
            cout << "Enter bird wingspan: ";
            cin >> _wingspan;
        }
        void output() const override {
            cout << "Bird name: " << _name << endl;
            cout << "\t Bird age: " << _age << endl;
            cout << "\t Bird weight: " << _weight << endl;
            cout << "\t Bird wingspan: " << _wingspan << endl;
        }
        
};

class fish : public animal {
    private: 
        string _name;
        int _age;
        float _weight;
        string _enviorment;
    public:
        void input() override {
            cout << "Enter fish name: ";
            cin >> _name;
            cout << "Enter fish age: ";
            cin >> _age;
            cout << "Enter fish weight: ";
            cin >> _weight;
            cout << "Enter fish enviorment: ";
            cin >> _enviorment;
        }
        void output() const override {
            cout << "Fish name: " << _name << endl;
            cout << "\t Fish age: " << _age << endl;
            cout << "\t Fish weight: " << _weight << endl;
            cout << "\t Fish enviorment: " << _enviorment << endl;
        }
};




int main() 
{
    vector<animal*> ListAnimals;
    
    char n;
    int count = 0;
    cout << "Enter N to begin : ";
    cin >> n;
    while (n == 'N')
    {
        int choice;
        cout << "Enter 1 for bird, 2 for fish: ";
        cin >> choice;
        animal* a = nullptr;
        // if (choice == 1) {
        //     a = new bird();
        // } else if (choice == 2) {
        //     a = new fish();
        // } else {
        //     cout << "Invalid choice!" << endl;
        //     continue;
        // }
        switch (choice) {
            case 1:
                a = new bird();
                break;
            case 2:
                a = new fish();
                break;
            default:
                cout << "Invalid choice!" << endl;
                continue;
        }
        
        a->input();
        ListAnimals.push_back(a);
        
        cout << "Do you want to add another animal? (Y/N): ";
        cin >> n;
        
    }
    cout << "List of animals:" << endl;
    for (const auto& animal : ListAnimals) {
        animal->output();
        cout << endl;
    }
    cout << "NUMBER OF ANIMALS : " <<  endl;
    for (const auto& animal : ListAnimals) {
        if (dynamic_cast<bird*>(animal)) {
            count ++ ;
        } 
    }
    cout<<"Number of birds: "<< count<<endl;
    cout<<"\nNumber of fish: "<< ListAnimals.size() - count <<endl;
     cout<<"\n"<<endl;

    for (animal* Animal : ListAnimals) {
        delete Animal;
    }

    // for (const auto& animal : ListAnimals) {
    //     delete animal; // 
    // cout<<" Sum of animals BASE ON CATEGORY :"<<;



    return 0;
}
