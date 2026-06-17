#include "temperature_units.h"


/* ============================================================
   CONVERTIR TEMPERATURA
   ============================================================ */

float temperature_convert(float temp_celsius, temperature_unit_t unit)
{
    switch(unit)
    {
        case TEMP_UNIT_FAHRENHEIT:

            return ((temp_celsius * 9.0f) / 5.0f) + 32.0f;

        case TEMP_UNIT_KELVIN:

            return temp_celsius + 273.15f;

        case TEMP_UNIT_CELSIUS:

        default:

            return temp_celsius;
    }
}


/* ============================================================
   STRING UNIDAD
   ============================================================ */

const char *temperature_unit_to_string(temperature_unit_t unit)
{
    switch(unit)
    {
        case TEMP_UNIT_FAHRENHEIT:

            return "F";

        case TEMP_UNIT_KELVIN:

            return "K";

        case TEMP_UNIT_CELSIUS:

        default:

            return "C";
    }
}

temperature_unit_t temperature_next_unit(temperature_unit_t unit)
{
    switch(unit)
    {
        case TEMP_UNIT_CELSIUS:
            return TEMP_UNIT_FAHRENHEIT;

        case TEMP_UNIT_FAHRENHEIT:
            return TEMP_UNIT_KELVIN;

        case TEMP_UNIT_KELVIN:
        default:
            return TEMP_UNIT_CELSIUS;
    }
}