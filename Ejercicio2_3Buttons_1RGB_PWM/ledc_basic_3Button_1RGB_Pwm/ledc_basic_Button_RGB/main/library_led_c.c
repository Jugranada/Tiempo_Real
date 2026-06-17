#include "library_led_c.h"
#include <math.h>

// =====================
// DRIVER LED 
// =====================

void config_led_rgb(led_rgb_t *led_rgb)
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = led_rgb->speed_mode,
        .duty_resolution  = led_rgb->duty_resolution,
        .timer_num        = led_rgb->timer,
        .freq_hz          = led_rgb->frequency,  
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel_red = {
        .speed_mode     = led_rgb->speed_mode,
        .channel        = led_rgb->led_red.channel,
        .timer_sel      = led_rgb->timer,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = led_rgb->led_red.gpio_num,
        .duty           = led_rgb->led_red.duty,
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_red));

    ledc_channel_config_t ledc_channel_green = {
        .speed_mode     = led_rgb->speed_mode,
        .channel        = led_rgb->led_green.channel,
        .timer_sel      = led_rgb->timer,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = led_rgb->led_green.gpio_num,
        .duty           = led_rgb->led_green.duty,
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_green));

    ledc_channel_config_t ledc_channel_blue = {
        .speed_mode     = led_rgb->speed_mode,
        .channel        = led_rgb->led_blue.channel,
        .timer_sel      = led_rgb->timer,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = led_rgb->led_blue.gpio_num,
        .duty           = led_rgb->led_blue.duty,
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_blue));
}

void set_led_rgb_given_struct(led_rgb_t *led_rgb)
{
    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_red.channel, led_rgb->led_red.duty));
    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_green.channel, led_rgb->led_green.duty));
    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_blue.channel, led_rgb->led_blue.duty));

    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_red.channel));
    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_green.channel));
    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_blue.channel));
}

void set_led_rgb_given_values(led_rgb_t *led_rgb, uint32_t duty_red, uint32_t duty_green, uint32_t duty_blue)
{
    led_rgb->led_red.duty = duty_red;
    led_rgb->led_green.duty = duty_green;
    led_rgb->led_blue.duty = duty_blue;

    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_red.channel, duty_red));
    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_green.channel, duty_green));
    ESP_ERROR_CHECK(ledc_set_duty(led_rgb->speed_mode, led_rgb->led_blue.channel, duty_blue));

    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_red.channel));
    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_green.channel));
    ESP_ERROR_CHECK(ledc_update_duty(led_rgb->speed_mode, led_rgb->led_blue.channel));
}

// =====================
// CAPA SISTEMA (RGB + BOTONES)
// =====================

void rgb_system_init(rgb_system_t *system, led_rgb_t *led_rgb, rgb_buttons_t buttons)
{
    system->led_rgb = led_rgb;
    system->buttons = buttons;
}

void rgb_system_config_buttons(rgb_system_t *system)
{
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_NEGEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << system->buttons.gpio_red) |
                        (1ULL << system->buttons.gpio_green) |
                        (1ULL << system->buttons.gpio_blue),
        .pull_up_en = 1,
        .pull_down_en = 0
    };

    ESP_ERROR_CHECK(gpio_config(&io_conf));
}

void rgb_system_handle_button(rgb_system_t *system, gpio_num_t pin)
{
    uint32_t max_duty = (1 << system->led_rgb->duty_resolution) - 1;
    uint32_t step = max_duty / 10;

    if (pin == system->buttons.gpio_red) {

        system->led_rgb->led_red.duty += step;
        if (system->led_rgb->led_red.duty > max_duty)
            system->led_rgb->led_red.duty = 0;
    }

    else if (pin == system->buttons.gpio_green) {

        system->led_rgb->led_green.duty += step;
        if (system->led_rgb->led_green.duty > max_duty)
            system->led_rgb->led_green.duty = 0;
    }

    else if (pin == system->buttons.gpio_blue) {

        system->led_rgb->led_blue.duty += step;
        if (system->led_rgb->led_blue.duty > max_duty)
            system->led_rgb->led_blue.duty = 0;
    }

    // Aplicar cambios al hardware
    set_led_rgb_given_struct(system->led_rgb);
}