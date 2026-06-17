/* ============================================================
   temperature_controller.c
   ============================================================ */

#include "temperature_controller.h"

#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include "thermistor.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TEMP_CONTROLLER";


/* ============================================================
   INICIALIZACION
   ============================================================ */

void temperature_controller_init(temperature_controller_t *controller,adc_channel_config_t *adc,led_rgb_t *rgb)
{
    controller->adc = adc;

    controller->rgb = rgb;

    controller->temperature = 0.0f;
}


/* ============================================================
   OBTENER TEMPERATURA
   ============================================================ */

float temperature_controller_get_temperature(temperature_controller_t *controller)
{
    /* --------------------------------------------------------
       LEER VOLTAJE ADC (mV)
       -------------------------------------------------------- */

    int voltage_mv =
        adc_channel_read_voltage(controller->adc);

    /* --------------------------------------------------------
       CONVERTIR mV -> V
       -------------------------------------------------------- */

    float voltage =
        ((float)voltage_mv) / 1000.0f;

    /* --------------------------------------------------------
       OBTENER TEMPERATURA
       -------------------------------------------------------- */

    float temperature =
        thermistor_get_temperature(voltage);

    controller->temperature = temperature;

    return temperature;
}


/* ============================================================
   ACTUALIZAR RGB
   ============================================================ */

void temperature_controller_update(temperature_controller_t *controller)
{
    float temperature =
        temperature_controller_get_temperature(controller);

    /* --------------------------------------------------------
       DEBUG SERIAL
       -------------------------------------------------------- */

    ESP_LOGI(
        TAG,
        "Temperatura: %.2f C",
        temperature
    );

    /* --------------------------------------------------------
       OBTENER DUTY MAXIMO PWM
       -------------------------------------------------------- */

    uint32_t pwm_max =
        (1 << controller->rgb->duty_resolution) - 1;

    /* --------------------------------------------------------
       LOGICA DE TEMPERATURA
       -------------------------------------------------------- */

    // Azul -> menor a 25C
    if (temperature < TEMP_LOW_THRESHOLD)
    {
        set_led_rgb_values(controller->rgb,0,0,pwm_max);
    }

    // Verde -> 25C a 35C
    else if (temperature <= TEMP_HIGH_THRESHOLD)
    {
        set_led_rgb_values(controller->rgb, 0, pwm_max, 0);
    }

    // Rojo -> mayor a 35C
    else
    {
        set_led_rgb_values(controller->rgb, pwm_max, 0, 0);
    }
}


/* ============================================================
   TAREA PRINCIPAL
   ============================================================ */

void temperature_controller_task(void *pvParameters)
{
    temperature_controller_t *controller =
        (temperature_controller_t *)pvParameters;

    while (1)
    {
        temperature_controller_update(controller);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}