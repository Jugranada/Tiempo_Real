#ifndef TEMPERATURE_UNITS_H
#define TEMPERATURE_UNITS_H

/* ============================================================
   ENUM UNIDADES TEMPERATURA
   ============================================================ */

typedef enum
{
    TEMP_UNIT_CELSIUS = 0,

    TEMP_UNIT_FAHRENHEIT,

    TEMP_UNIT_KELVIN

} temperature_unit_t;


/* ============================================================
   FUNCIONES
   ============================================================ */

float temperature_convert(float temp_celsius, temperature_unit_t unit);

const char *temperature_unit_to_string(temperature_unit_t unit);

temperature_unit_t temperature_next_unit(temperature_unit_t unit);

#endif