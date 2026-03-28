#include <iostream>
#include <vector>

using namespace std;

class TrafficDevice {
    public :
        virtual ~TrafficDevice() {} // virtual destructor
        virtual void info() = 0; // pure virtual function
        virtual void output() const =0 ;// pure virtual function 
// 
};

class Car : public TrafficDevice {
    private:
        int _numbersit ;
        int _maxxspeed;
    public:
        void info() override {
            cout<<"Enter number of seats: ";
            cin>> _numbersit ;
            cout<<"\n"<<endl;
            cout<<"Enter max speed: " ;
            cin>> _maxxspeed ;
      
        }
        int getMaxSpeed() const {
            return _maxxspeed;
        }
        void output() const override {
            cout << "Number seats of this Car: " << _numbersit << " " << "maxspeed : " << _maxxspeed << endl;
        }
};

class Motorcycle : public TrafficDevice {
    private:
        int _maxSpeed;
        int _cylinderCapacity;
    public:
   
        void info() override {
            cout << "Enter max speed: " ;cin>> _maxSpeed ;
            cout <<"\n"<<endl;
            cout << "Enter cylinder capacity: " ;cin>> _cylinderCapacity ;
        }
        int getMaxSpeed() const {
            return _maxSpeed;
        }
        void output() const override {
            cout << "Max speed of this Motorcycle: " << _maxSpeed << " " << "cylinder capacity : " << _cylinderCapacity << endl; 
           
        }
};

int main()
{
    vector<TrafficDevice*> devicces;
    char index;
    int count =0;
    cout <<"Enter N to begin or Q to quit: " << endl;
    cin >> index;
    while (index =='N'|| index == 'n') {

            cout << "Enter 1 for Car or 2 for Motorcycle: " << endl;
            cin >> index;
            TrafficDevice* a = nullptr;
            if (index == '1') {
                a = new Car();
            } else if (index == '2') {
                a = new Motorcycle();
            } else {
                cout << "Invalid input. Please try again." << endl;
            }
            a ->info();
            devicces.push_back(a);
     
            cout << "Do you want to add another device? (Y/N): ";
            cin >> index;
    }
    cout<<"List of devices: " << endl;
    for (const auto& device : devicces) {
        device->output();
        cout  << endl;
    }   
    for (const auto& device : devicces) {
        if(dynamic_cast<Car*>(device)) 
        {
            count++;
        }
    }
    cout << "Number of Cars: " << count << endl;
    cout << "\nNumber of Motorcycles: " << devicces.size() - count << endl;
    cout << "\n"<<endl; 
    int a1 = 0;
    int a2 = 0;
    float avr = 0.0;
    float avr1 = 0.0;
    cout << "average speed for each devices : " << endl;

    for (const auto& device : devicces) {
        if (Car* car = dynamic_cast<Car*>(device)) {
           avr +=  car->getMaxSpeed();
            a1++;
        }
    }
    
    for (const auto& device : devicces) {
        if (Motorcycle* motorcycle = dynamic_cast<Motorcycle*>(device)) {
            avr1 += motorcycle->getMaxSpeed();
            a2++;
        }
    }
    
    if (a1 > 0) {
        avr /= a1; // Tính trung bình nếu có ít nhất 1 đối tượng Car
        cout << "Average speed of Cars: " << avr << endl;
    } else {
        cout << "No Cars found to calculate average speed." << endl;
    }

    for (auto device : devicces) {
        delete device; // free memory
    }
    
    if (a2 > 0) {
        avr1 /= a2; // Tính trung bình nếu có ít nhất 1 đối tượng Motorcycle
        cout << "Average speed of Motorcycles: " << avr1 << endl;
    } else {
        cout << "No Motorcycles found to calculate average speed." << endl;
    }
    

    return 0;
}