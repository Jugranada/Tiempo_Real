#ifndef LIBRARY_LED_C_H
#define LIBRARY_LED_C_H


#include "driver/ledc.h"
#include "driver/gpio.h"
#include <stdio.h>

// =====================
// ESTRUCTURAS BASE
// =====================

typedef struct{    
    uint32_t duty;    
    gpio_num_t gpio_num;
    ledc_channel_t channel;    
} led_t;

typedef struct{
    led_t led_red;
    led_t led_green;
    led_t led_blue;
    ledc_timer_t timer;
    ledc_timer_bit_t duty_resolution;
    uint32_t frequency;
    ledc_mode_t speed_mode;
} led_rgb_t;

// =====================
// DRIVER LED RGB
// =====================

// Configura un LED RGB (PWM)
void config_led_rgb(led_rgb_t *led_rgb);

// Aplica valores ya guardados en la estructura
void set_led_rgb(led_rgb_t *led_rgb);

// Asigna valores directamente (más usada)
void set_led_rgb_values(led_rgb_t *led_rgb, uint32_t duty_red, uint32_t duty_green, uint32_t duty_blue);

#endif