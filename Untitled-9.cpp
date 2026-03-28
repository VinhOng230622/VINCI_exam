#include <iostream>
#include <vector>
#include <utility> // for pair

using namespace std;


class Receipt{
    public :
        virtual void AddInfo() = 0; 
        virtual void ShowInfo() = 0; // pure virtual function
        virtual ~Receipt() {}// virtual destructor
};


class ReceiptFactory {
    public:
        string _Name_Items;
        int _Number_Items;
        float _Price_Items;
        
        ReceiptFactory(string Name_Items, int Number_Items, float Price_Items) 
                : _Name_Items(Name_Items), _Number_Items(Number_Items), _Price_Items(Price_Items) {}
      
        void Display() 
        {
            cout << "Name: " << _Name_Items << endl;
            cout << "\tNumber: " << _Number_Items << endl;
            cout << "\tPrice: " << _Price_Items << endl;
            cout <<"\n"<<"-------------------------" << endl;
        }
};

class PaperReceipt : public Receipt {
    private:
        string Address;
        ReceiptFactory* factory;
    public:
    void AddInfo() override {
        cout << "Enter Address: ";
        cin >> Address;

        // Nhập thông tin sản phẩm
        string name;
        int number;
        float price;
        cout << "Enter Product Name: ";
        cin >> name;
        cout << "Enter Product Quantity: ";
        cin >> number;
        cout << "Enter Product Price: ";
        cin >> price;

        // Tạo đối tượng ReceiptFactory
        factory = new ReceiptFactory(name, number, price);
        if(factory) {
            factory->Display();
        }
    }
    void ShowInfo() override {
            cout << "Address: " << Address << endl;
        }


};

class EnternetReceipt : public Receipt {
    private:
        string Email;
        ReceiptFactory* factory;
    public:
    void AddInfo() override {
        cout << "Enter Email: ";
        cin >> Email;

        // Nhập thông tin sản phẩm
        string name;
        int number;
        float price;
        cout << "Enter Product Name: ";
        cin >> name;
        cout << "Enter Product Quantity: ";
        cin >> number;
        cout << "Enter Product Price: ";
        cin >> price;

        // Tạo đối tượng ReceiptFactory
        factory = new ReceiptFactory(name, number, price);
    }

        void ShowInfo() override {
            cout << "Email: " << Email << endl;
        }
        
        void Display() {
            factory->Display(); // Gọi phương thức Display của ReceiptFactory
        }
};

int main () {

    char choice;
    int x;
    cout<<"Enter Y to begin : ";
    cin >> choice;

    vector <pair<Receipt*, ReceiptFactory*>> Receiptlist;
    while (choice == 'Y' || choice == 'y') {
        cout << "Enter 1 for Paper Receipt, 2 for Enternet Receipt: ";
        cin >> x;
        Receipt* a = nullptr; // Initialize pointer to nullptr
        // switch (x) {
        //     case 1: {
        //         a = new PaperReceipt();
        //     }
        //     case 2 : {
        //         a = new EnternetReceipt();
        //     }
        //     default: {
        //         cout << "Invalid choice" << endl;
        //         break;
        //     }
        // }
        if (x == 1 )
        {
             a = new PaperReceipt();
        }
        else if( x == 2)
        { 
             a = new EnternetReceipt();
        }
        else 
        {
              cout << "Invalid choice" << endl;
        //         break;
        }
    
    
        if (a != nullptr) {
            a->AddInfo();
            Receiptlist.push_back({a, nullptr}); 
        }
        cout << "Do you want to add another receipt? (Y/N): ";
        cin >> choice;
    }
    
 cout << "\nList of Receipts:\n";
    for (const auto& pair1000 : Receiptlist) {
            pair1000.first->ShowInfo(); // Hiển thị thông tin Receipt
            cout << endl;
        }
    // Giải phóng bộ nhớ
    for (auto& pair : Receiptlist) {
        delete pair.first;
    }

    return 0;
}




        


