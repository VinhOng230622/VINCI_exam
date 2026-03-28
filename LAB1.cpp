#include "LAB1.h"
#include <Arduino.h>

LAB1 :: LAB1(int led) : led_pin(led) {}

void LAB1 :: setup(int led)
{
     pinMode(led, OUTPUT); // Set the pin as output
} 

void LAB1 :: BLINK1(int led)
{
     digitalWrite(led, HIGH);
     delay(5000);
     digitalWrite(led, LOW);
     delay(1000);
}
     
