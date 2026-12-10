/**
 * @file    Thermistor.h
 * @brief   Thermistor class: converts the ADC value read on a voltage
 *          divider (NTC thermistor + fixed resistor) into a temperature,
 *          using the Beta parameter equation.
 *
 *          Wiring:  Vcc --- Rt (NTC) ---+--- R0 --- GND
 *                                       |
 *                                 analog input (Vt)
 */

#ifndef THERMISTOR_H
#define THERMISTOR_H

/// Offset between the Kelvin and Celsius scales
const double ZERO_CELSIUS = 273.15;

class Thermistor
{
private:
    double Rref;                  ///< Thermistor resistance at the reference temperature T0 (ohms)
    double R0;                    ///< Fixed resistor of the voltage divider (ohms)
    double Beta;                  ///< Beta coefficient of the thermistor (K)
    double T0;                    ///< Reference temperature (K), usually 298.15 K (25 degC)
    double Vcc;                   ///< Supply voltage of the voltage divider (V)
    unsigned samplingBitsNumber;  ///< ADC resolution in bits (10 on Arduino UNO)

public:
    /**
     * @brief Constructor
     * @param Rref               Thermistor resistance at T0 (ohms)
     * @param R0                 Fixed resistor of the voltage divider (ohms)
     * @param Beta               Beta coefficient (K)
     * @param samplingBitsNumber ADC resolution in bits (default: 10)
     * @param Vcc                Supply voltage in volts (default: 5 V)
     * @param T0                 Reference temperature in Kelvin (default: 298.15 K)
     */
    Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber = 10,
               double Vcc = 5, double T0 = 298.15);

    /**
     * @brief  Computes the temperature from the ADC value
     * @param  adc  Digital value read on the analog input
     * @param  unit 'K' for Kelvin, 'C' for Celsius, 'F' for Fahrenheit
     * @return Temperature in the requested unit (NAN if adc is out of range)
     */
    double getTemperature(double adc, char unit = 'K');
};

#endif // THERMISTOR_H
