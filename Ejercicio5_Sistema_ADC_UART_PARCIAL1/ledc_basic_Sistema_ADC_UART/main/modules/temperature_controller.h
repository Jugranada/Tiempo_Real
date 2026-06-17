#ifndef TEMPERATURE_CONTROLLER_H
#define TEMPERATURE_CONTROLLER_H

#include <stdint.h>

#include "drv_adc.h"
#include "drv_uart.h"
#include "drv_ledrgb_ledc.h"

#include "temperature_units.h"


/* ============================================================
   ESTRUCTURAS RGB TEMPERATURA
   ============================================================ */

typedef struct
{
    float min;

    float max;

} temperature_range_t;


typedef struct
{
    temperature_range_t red;

    temperature_range_t green;

    temperature_range_t blue;

    float red_intensity;

    float green_intensity;

    float blue_intensity;

} rgb_temperature_config_t;


/* ============================================================
   ESTRUCTURA CONTROLADOR TEMPERATURA
   ============================================================ */

typedef struct
{
    /* --------------------------------------------------------
       HARDWARE TAREA 1 - 2
       -------------------------------------------------------- */

    adc_channel_config_t *adc;

    uart_controller_t *uart;

    led_rgb_t *rgb_led;


    /* --------------------------------------------------------
       HARDWARE TAREA 4
       -------------------------------------------------------- */

    adc_channel_config_t *pot_adc;

    led_rgb_t *rgb_led_2;


    /* --------------------------------------------------------
       ESTADO TEMPERATURA
       -------------------------------------------------------- */

    float temperature;


    /* --------------------------------------------------------
       CONFIGURACION GENERAL
       -------------------------------------------------------- */

    temperature_unit_t unit;

    uint32_t print_period_ms;


    /* --------------------------------------------------------
       CONFIGURACION RGB TAREA 2
       -------------------------------------------------------- */

    rgb_temperature_config_t rgb_config;


    /* --------------------------------------------------------
       CONFIGURACION TAREA 4
       -------------------------------------------------------- */

    float red_threshold;

} temperature_controller_t;


/* ============================================================
   FUNCIONES PRINCIPALES
   ============================================================ */

void temperature_controller_init(temperature_controller_t *controller, adc_channel_config_t *adc, uart_controller_t *uart, led_rgb_t *rgb_led, adc_channel_config_t *pot_adc, led_rgb_t *rgb_led_2);

float temperature_controller_get_temperature(temperature_controller_t *controller);

void temperature_controller_print(temperature_controller_t *controller);

void temperature_controller_update_rgb(temperature_controller_t *controller);


/* ============================================================
   CONFIGURACION GENERAL
   ============================================================ */

void temperature_controller_set_unit(temperature_controller_t *controller, temperature_unit_t unit);

void temperature_controller_set_period(temperature_controller_t *controller, uint32_t seconds);

void temperature_controller_next_unit(temperature_controller_t *controller);


/* ============================================================
   CONFIGURACION RGB
   ============================================================ */

void temperature_controller_set_red_min(temperature_controller_t *controller, float value);

void temperature_controller_set_red_max(temperature_controller_t *controller, float value);

void temperature_controller_set_green_min(temperature_controller_t *controller, float value);

void temperature_controller_set_green_max(temperature_controller_t *controller, float value);

void temperature_controller_set_blue_min(temperature_controller_t *controller, float value);

void temperature_controller_set_blue_max(temperature_controller_t *controller, float value);


/* ============================================================
   CONFIGURACION INTENSIDAD RGB
   ============================================================ */

void temperature_controller_set_red_intensity(temperature_controller_t *controller, float intensity);

void temperature_controller_set_green_intensity(temperature_controller_t *controller, float intensity);

void temperature_controller_set_blue_intensity(temperature_controller_t *controller, float intensity);


/* ============================================================
   TAREA 4 - POTENCIOMETRO Y RGB2
   ============================================================ */

void temperature_controller_update_red_threshold(temperature_controller_t *controller);

void temperature_controller_update_red2(temperature_controller_t *controller);

void temperature_controller_set_threshold(temperature_controller_t *controller, float value);

float temperature_controller_get_threshold(temperature_controller_t *controller);


#endif