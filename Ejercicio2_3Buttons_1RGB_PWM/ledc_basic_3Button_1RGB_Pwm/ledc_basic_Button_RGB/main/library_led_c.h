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
// DRIVER LED 
// =====================

void config_led_rgb(led_rgb_t *led_rgb);
void set_led_rgb_given_struct(led_rgb_t *led_rgb);
void set_led_rgb_given_values(led_rgb_t *led_rgb, uint32_t duty_red, uint32_t duty_green, uint32_t duty_blue);

// =====================
// NUEVA CAPA: SISTEMA RGB + BOTONES
// =====================

// Estructura de botones
typedef struct{
    gpio_num_t gpio_red;
    gpio_num_t gpio_green;
    gpio_num_t gpio_blue;
} rgb_buttons_t;

// Sistema completo (LED + botones)
typedef struct{
    led_rgb_t *led_rgb;     // referencia al LED RGB (driver existente)
    rgb_buttons_t buttons;  // botones asociados
} rgb_system_t;

// =====================
// FUNCIONES DEL SISTEMA
// =====================

// Inicializa el sistema
void rgb_system_init(rgb_system_t *system, led_rgb_t *led_rgb, rgb_buttons_t buttons);

void rgb_system_config_buttons(rgb_system_t *system);

// Maneja evento de botón (recibe GPIO presionado)
void rgb_system_handle_button(rgb_system_t *system, gpio_num_t pin);
