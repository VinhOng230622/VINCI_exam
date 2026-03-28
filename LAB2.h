#ifndef LAB2_H
#define LAB2_H
#include <Arduino.h>
#include <Wire.h>
class LAB2
{
    
    protected:
        int button_a;
        
    public:
    LAB2(int pin_a) : button_a(pin_a)()
    {
        pinMode(button_a, INPUT_PULLUP);
    }
    bool isPressed()
    {
        return digitalRead(button_a) == LOW;
    }

    bool isReleased()
    {
        return digitalRead(button_a) == HIGH;
    }
    
        
}

#endif