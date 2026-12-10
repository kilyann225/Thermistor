#include "Thermistor.h"
#include <math.h>

// CONSTRUCTOR : stores the thermistor parameters
Thermistor::Thermistor(double Rref, double R0, double Beta, unsigned samplingBitsNumber,
                       double Vcc, double T0)
    : Rref(Rref), R0(R0), Beta(Beta), T0(T0), Vcc(Vcc),
      samplingBitsNumber(samplingBitsNumber)
{
}

// GET TEMPERATURE : converts the ADC value into a temperature
double Thermistor::getTemperature(double adc, char unit)
{
    // Maximum ADC value : 2^n - 1 (1023 on Arduino UNO)
    double adcMax = pow(2.0, samplingBitsNumber) - 1.0;

    // Impossible values (division by zero or ln(0))
    if (adc <= 0 || adc >= adcMax)
        return NAN;

    // Thermistor resistance : Rt = R0 * ((2^n - 1) / ADC - 1)
    double Rt = R0 * (adcMax / adc - 1.0);

    // Temperature in Kelvin : T = 1 / (1/T0 + (1/Beta) * ln(Rt/Rref))
    double T = 1.0 / (1.0 / T0 + log(Rt / Rref) / Beta);

    if (unit == 'C')
        return T - ZERO_CELSIUS;
    if (unit == 'F')
        return (T - ZERO_CELSIUS) * 9.0 / 5.0 + 32.0;
    return T;
}