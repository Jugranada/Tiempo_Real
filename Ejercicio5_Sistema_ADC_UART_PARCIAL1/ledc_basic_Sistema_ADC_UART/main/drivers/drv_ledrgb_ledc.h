#ifndef LIBRARY_LED_C_H
#define LIBRARY_LED_C_H

#include "driver/ledc.h"
#include "driver/gpio.h"

#include <stdio.h>
#include <stdint.h>

// =====================
// ESTRUCTURAS BASE
// =====================

typedef struct
{
    uint32_t duty;

    gpio_num_t gpio_num;

    ledc_channel_t channel;

} led_t;


typedef struct
{
    led_t led_red;

    led_t led_green;

    led_t led_blue;

    ledc_timer_t timer;

    ledc_timer_bit_t duty_resolution;

    uint32_t frequency;

    ledc_mode_t speed_mode;

    uint32_t max_duty;

} led_rgb_t;


// =====================
// DRIVER LED RGB
// =====================

// Configura un LED RGB (PWM)
void config_led_rgb(led_rgb_t *led_rgb);

// Aplica valores ya guardados en la estructura
void set_led_rgb(led_rgb_t *led_rgb);

// Asigna valores directamente
void set_led_rgb_values(led_rgb_t *led_rgb, uint32_t duty_red, uint32_t duty_green, uint32_t duty_blue);

// Cambiar solo LED rojo
void set_led_red(led_rgb_t *led_rgb, uint32_t duty_red);

// Intensidad flotante (0.0 - 1.0)
void set_led_rgb_intensity(led_rgb_t *led_rgb, float red, float green, float blue);

#endif