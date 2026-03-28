#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

class TempSensor
{
	private : 
		uint8_t _pinSen;
	public:
		TempSensor(uint8_t pinSen): _pinSen(pinSen); 
		virtual void display() = 0 ; 
		virtual int process() = 0;
};

class DS18B20 : public TempSensor 
{
	private:
        OneWire* oneWire; // Con trỏ đến đối tượng OneWire
        DallasTemperature* sensors; // Con trỏ đến đối tượng DallasTemperature
        float temperature; // Biến tĩnh để lưu trữ instance duy nhất của lớp
        
	public :
		DS18B20(uint8_t pin) : TempSensor(pin)
        {
        		oneWire = new OneWire(_pinSen);
    			sensor = new DallasTemperature(&oneWire);
        	}; 
        void begin() // Khởi tạo cảm biến
        {
        	sensor -> begin();
        }
        int process() override // Đọc nhiệt độ
        {
        	senssor ->requestTemperatures();
    		 temperature = sensor->getTempCByIndex(0);
    		if (temperature == DEVICE_DISCONNECTED_C) 
    		{
        		Serial.println("Error: Could not read temperature data.");
        		return DEVICE_DISCONNECTED_C;
    		}
    		return (int)temperature;
        }


        ~DS18B20()
        {
        	    delete sensors;
      			delete oneWire;
        }
        ; // Destructor để giải phóng bộ nhớ
};

class LM35 : public Tempsensor 
{
	private: 
		  uint8_t _pinSen;
		  int temp_adc_val;
  		  float temp_val;
	public :
		LM35(uint8_t pinSen) : TempSensor(pinSen){};

		int process() override
		{
			 temp_adc_val = analogRead(_pinSen);  /* Read Temperature */
 			 temp_val = (temp_adc_val * 4.88);      /* Convert adc value to equivalent voltage */
 			 temp_val = (temp_val/10);  /* LM35 gives output of 10mv/°C */
			return (int)temp_val;
		}

		void display() override
		{
			Serial.print("Nhiệt độ LM35: ");
      		Serial.print(temp_val);
      		Serial.println(" °C");
		}



};


#endif