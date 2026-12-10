#include <Arduino.h>
#include "Thermistor.h"

const int THERMISTOR_PIN = A0;   // analog input connected to the divider midpoint

// NTC 10k (Beta = 3950 K), fixed resistor R0 = 10k, 10-bit ADC, Vcc = 5 V, T0 = 25 degC
Thermistor thermistor(10000, 10000, 3950, 10, 5.0, 298.15);

void setup()
{
    Serial.begin(9600);
}

void loop()
{
    int adc = analogRead(THERMISTOR_PIN);
    double temperature = thermistor.getTemperature(adc, 'C');

    Serial.print("Temperature = ");
    Serial.print(temperature, 1);
    Serial.println(" C");

    delay(5000);                  // every 5 seconds
}