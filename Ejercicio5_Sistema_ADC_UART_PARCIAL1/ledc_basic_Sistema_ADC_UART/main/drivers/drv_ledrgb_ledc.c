#include "drv_ledrgb_ledc.h"

// =====================
// CONFIGURACIÓN PWM
// =====================

void config_led_rgb(led_rgb_t *led_rgb)
{
    // Calcular duty máximo
    led_rgb->max_duty = (1 << led_rgb->duty_resolution) - 1;

    // Configurar timer PWM
    ledc_timer_config_t ledc_timer = {

        .speed_mode       = led_rgb->speed_mode,

        .duty_resolution  = led_rgb->duty_resolution,

        .timer_num        = led_rgb->timer,

        .freq_hz          = led_rgb->frequency,

        .clk_cfg          = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));


    // Configurar canal ROJO
    ledc_channel_config_t ch_red = {

        .speed_mode = led_rgb->speed_mode,

        .channel    = led_rgb->led_red.channel,

        .timer_sel  = led_rgb->timer,

        .intr_type  = LEDC_INTR_DISABLE,

        .gpio_num   = led_rgb->led_red.gpio_num,

        .duty       = led_rgb->led_red.duty,

        .hpoint     = 0
    };

    ESP_ERROR_CHECK(ledc_channel_config(&ch_red));


    // Configurar canal VERDE
    ledc_channel_config_t ch_green = {

        .speed_mode = led_rgb->speed_mode,

        .channel    = led_rgb->led_green.channel,

        .timer_sel  = led_rgb->timer,

        .intr_type  = LEDC_INTR_DISABLE,

        .gpio_num   = led_rgb->led_green.gpio_num,

        .duty       = led_rgb->led_green.duty,

        .hpoint     = 0
    };

    ESP_ERROR_CHECK(ledc_channel_config(&ch_green));


    // Configurar canal AZUL
    ledc_channel_config_t ch_blue = {

        .speed_mode = led_rgb->speed_mode,

        .channel    = led_rgb->led_blue.channel,

        .timer_sel  = led_rgb->timer,

        .intr_type  = LEDC_INTR_DISABLE,

        .gpio_num   = led_rgb->led_blue.gpio_num,

        .duty       = led_rgb->led_blue.duty,

        .hpoint     = 0
    };

    ESP_ERROR_CHECK(ledc_channel_config(&ch_blue));
}


// =====================
// ACTUALIZAR DESDE STRUCT
// =====================

void set_led_rgb(led_rgb_t *led_rgb)
{
    ledc_set_duty(led_rgb->speed_mode, led_rgb->led_red.channel, led_rgb->led_red.duty);
    ledc_set_duty(led_rgb->speed_mode, led_rgb->led_green.channel, led_rgb->led_green.duty);
    ledc_set_duty( led_rgb->speed_mode, led_rgb->led_blue.channel, led_rgb->led_blue.duty);

    ledc_update_duty(led_rgb->speed_mode, led_rgb->led_red.channel);
    ledc_update_duty(led_rgb->speed_mode, led_rgb->led_green.channel);
    ledc_update_duty(led_rgb->speed_mode, led_rgb->led_blue.channel);
}


// =====================
// ACTUALIZAR DIRECTO
// =====================

void set_led_rgb_values(led_rgb_t *led_rgb, uint32_t duty_red, uint32_t duty_green, uint32_t duty_blue)
{
    led_rgb->led_red.duty   = duty_red;

    led_rgb->led_green.duty = duty_green;

    led_rgb->led_blue.duty  = duty_blue;

    set_led_rgb(led_rgb);
}


// =====================
// CAMBIAR SOLO ROJO
// =====================

void set_led_red(led_rgb_t *led_rgb, uint32_t duty_red)
{
    led_rgb->led_red.duty = duty_red;

    ledc_set_duty(led_rgb->speed_mode, led_rgb->led_red.channel, duty_red);

    ledc_update_duty(led_rgb->speed_mode, led_rgb->led_red.channel);
}


// =====================
// INTENSIDAD RGB
// =====================

void set_led_rgb_intensity(led_rgb_t *led_rgb, float red, float green, float blue)
{
    if (red < 0.0f) red = 0.0f;
    if (red > 1.0f) red = 1.0f;

    if (green < 0.0f) green = 0.0f;
    if (green > 1.0f) green = 1.0f;

    if (blue < 0.0f) blue = 0.0f;
    if (blue > 1.0f) blue = 1.0f;

    uint32_t red_duty = (uint32_t)(red * led_rgb->max_duty);

    uint32_t green_duty = (uint32_t)(green * led_rgb->max_duty);

    uint32_t blue_duty = (uint32_t)(blue * led_rgb->max_duty);

    set_led_rgb_values(led_rgb, red_duty, green_duty, blue_duty);
}