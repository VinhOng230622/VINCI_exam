#ifndef LAB3_H
#define LAB3_H

#include <Arduino.h>

class LAB3
{
    private :
        uint8_t* _pin;
        bool _state;
    public : 
        LAB3(uint8_t &pin) : _pin(&pin), _state(state) 
        {
            *_pin = pin;
            pinMode(_pin, OUTPUT);
            _state = LOW;
        }

        void on() {
            _state = true ;
            digitalWrite(_pin, HIGH);
        }

        void off() {
            _state = false;
            digitalWrite(_pin, LOW);
        }

        bool state;
        bool toggle() 
        {
            state = !_state; 
            if (state) {
                on();
            } else {
                off();
            }
            return state;
        }
            
}


#endif // LAB3_H