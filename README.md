# Thermistor library

**Author:** kilyann bosson (kilyann225) – December 2026

BTS CIEL – Lycée Charles de Foucauld, Nancy (France)

## Description

This library measures temperature with an **NTC thermistor** wired in a voltage divider.
It converts the value read on an analog input (ADC) into a temperature using the
**Beta parameter equation**, and returns it in Kelvin, Celsius or Fahrenheit.
It works on Arduino UNO, ESP32 or any other board: just set the ADC resolution and the supply voltage.

## Wiring

       Vcc
        |
       [Rt]   NTC thermistor
        |
        +------> Analog input (Vt)
        |
       [R0]   fixed resistor
        |
       GND

The constructor of the class receives, in order:

| Term | Meaning |
|------|---------|
| **Rref** | Thermistor resistance at the reference temperature T0 (ohms) |
| **R0** | Fixed resistor in series with the thermistor (ohms), usually equal to Rref |
| **Beta** | Beta coefficient of the thermistor, given by the manufacturer (K) |
| **samplingBitsNumber** | ADC resolution in bits (10 on Arduino UNO by default) |
| **Vcc** | Supply voltage of the divider (5 V by default) |
| **T0** | Reference temperature in Kelvin (298.15 K = 25 °C by default) |

Other terms on the diagram:

| Term | Meaning |
|------|---------|
| **Rt** | Thermistor resistance at the measured temperature (ohms) |
| **Vt** | Voltage across R0, read by the analog input |
| **ADC** | Digital value read on the analog input |

## Example

    #include <Arduino.h>
    #include <Thermistor.h>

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