
#include <iostream>
#include <queue>

using namespace std;

int main()
{
    queue<float> sensor_signals;
    int max_size = 20;
    //set the maximum size of the queue
    while(sensor_signals.size() < max_size)
    {
        
            float signal;
            cout << "Enter sensor signal (or -1 to stop): ";
            cin >> signal;

            if (signal == -1)
                break;
            sensor_signals.push(signal);
        
    }

    // Tính trung bình
        float sum = 0.0;
        
        queue<float> temp = sensor_signals; // Create a copy of the queue to iterate through
        while (!temp.empty()) {
            sum += temp.front();
            temp.pop();
        }

        std::cout << "Giá trị trung bình trượt: " << (sum / sensor_signals.size()) << std::endl;
    return 0;
}