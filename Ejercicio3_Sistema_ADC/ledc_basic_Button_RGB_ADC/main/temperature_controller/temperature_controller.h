#ifndef TEMPERATURE_CONTROLLER_H
#define TEMPERATURE_CONTROLLER_H

#include <stdint.h>

#include "library_adc.h"
#include "library_led_c.h"


/* ============================================================
   RANGOS DE TEMPERATURA
   ============================================================ */

#define TEMP_LOW_THRESHOLD        (25.0f)
#define TEMP_HIGH_THRESHOLD       (35.0f)


/* ============================================================
   ESTRUCTURA CONTROLADOR
   ============================================================ */

typedef struct
{
    // ADC del termistor
    adc_channel_config_t *adc;

    // LED RGB
    led_rgb_t *rgb;

    // Última temperatura calculada
    float temperature;

} temperature_controller_t;


// Inicializar controlador
void temperature_controller_init(
    temperature_controller_t *controller,
    adc_channel_config_t *adc,
    led_rgb_t *rgb
);

// Obtener temperatura actual
float temperature_controller_get_temperature(
    temperature_controller_t *controller
);

// Actualizar lógica RGB según temperatura
void temperature_controller_update(
    temperature_controller_t *controller
);

// Tarea FreeRTOS
void temperature_controller_task(void *pvParameters);

#endif