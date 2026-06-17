#include "thermistor.h"

/* ============================================================
   VOLTAJE → RESISTENCIA
   ============================================================ */

float thermistor_voltage_to_resistance(float voltage)
{
    // Protección contra división por cero
    if (voltage <= 0.0f || voltage >= THERMISTOR_VCC)
    {
        return -1.0f; // Error
    }

    return THERMISTOR_R_FIXED *
           (voltage / (THERMISTOR_VCC - voltage));
}


/* ============================================================
   RESISTENCIA → TEMPERATURA (FORMULA BETA)
   ============================================================ */

float thermistor_resistance_to_temperature(float resistance)
{
    if (resistance <= 0.0f)
    {
        return -273.15f; // Error
    }

    // ln(R/R25)
    float ln_value = logf(resistance / THERMISTOR_R25);

    // Formula Beta
    float temp_kelvin = 1.0f /
        ((1.0f / THERMISTOR_T0) +
        (1.0f / THERMISTOR_BETA) * ln_value);

    // Convertir a Celsius
    return temp_kelvin - 273.15f;
}


/* ============================================================
   FUNCION COMPLETA: VOLTAJE → TEMPERATURA
   ============================================================ */

float thermistor_get_temperature(float voltage)
{
    float resistance =
        thermistor_voltage_to_resistance(voltage);

    if (resistance < 0)
    {
        return -273.15f;
    }

    return thermistor_resistance_to_temperature(resistance);
}