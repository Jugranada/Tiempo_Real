/* LEDC (LED Controller) basic example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "library_led_c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

// =====================
// CONFIG LED 
// =====================

#define LEDC_TIMER              LEDC_TIMER_0

#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_CHANNEL_G          LEDC_CHANNEL_1
#define LEDC_CHANNEL_B          LEDC_CHANNEL_2
#define LEDC_DUTY_RES           LEDC_TIMER_13_BIT
#define LEDC_FREQUENCY          (4000)

#define LED_RGB_1_RED_GPIO       (13)
#define LED_RGB_1_GREEN_GPIO     (12)
#define LED_RGB_1_BLUE_GPIO      (14)

// =====================
// CONFIG BOTONES
// =====================

#define BUTTON_RED_GPIO     (4)
#define BUTTON_GREEN_GPIO   (16)
#define BUTTON_BLUE_GPIO    (17)

// =====================
// COLA (Queue)
// =====================

static QueueHandle_t gpio_evt_queue = NULL;

// =====================
// ISR (INTERRUPCIÓN)
// =====================

static void IRAM_ATTR gpio_isr_handler(void* arg)
{
    gpio_num_t gpio_num = (gpio_num_t) arg;
    xQueueSendFromISR(gpio_evt_queue, &gpio_num, NULL);
}

// =====================
// TASK (PROCESAMIENTO)
// =====================

void button_task(void *arg)
{
    rgb_system_t *system = (rgb_system_t *) arg;
    gpio_num_t io_num;

    while (1) {
        if (xQueueReceive(gpio_evt_queue, &io_num, portMAX_DELAY)) {

            // Lógica del sistema
            rgb_system_handle_button(system, io_num);
        }
    }
}

// =====================
// MAIN
// =====================

void app_main(void)
{
    // =====================
    // LED RGB (igual que antes)
    // =====================

    led_rgb_t led_rgb1 = {
        .led_red = {
            .duty = 0,
            .gpio_num = LED_RGB_1_RED_GPIO,
            .channel = LEDC_CHANNEL_0
        },
        .led_green = {
            .duty = 0,
            .gpio_num = LED_RGB_1_GREEN_GPIO,
            .channel = LEDC_CHANNEL_1
        },
        .led_blue = {
            .duty = 0,
            .gpio_num = LED_RGB_1_BLUE_GPIO,
            .channel = LEDC_CHANNEL_2
        },
        .timer = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .frequency = LEDC_FREQUENCY,
        .speed_mode = LEDC_LOW_SPEED_MODE
    };

    config_led_rgb(&led_rgb1); 

    // =====================
    // SISTEMA RGB + BOTONES
    // =====================

    rgb_buttons_t buttons = {
        .gpio_red = BUTTON_RED_GPIO,
        .gpio_green = BUTTON_GREEN_GPIO,
        .gpio_blue = BUTTON_BLUE_GPIO
    };

    rgb_system_t system;

    rgb_system_init(&system, &led_rgb1, buttons);
    rgb_system_config_buttons(&system);

    // =====================
    // CONFIGURAR ISR
    // =====================

    gpio_evt_queue = xQueueCreate(10, sizeof(gpio_num_t));

    gpio_install_isr_service(0);

    gpio_isr_handler_add(BUTTON_RED_GPIO, gpio_isr_handler, (void*) BUTTON_RED_GPIO);
    gpio_isr_handler_add(BUTTON_GREEN_GPIO, gpio_isr_handler, (void*) BUTTON_GREEN_GPIO);
    gpio_isr_handler_add(BUTTON_BLUE_GPIO, gpio_isr_handler, (void*) BUTTON_BLUE_GPIO);

    // =====================
    // CREAR TASK
    // =====================

    xTaskCreate(button_task, "button_task", 2048, &system, 10, NULL);

    // Mantener app_main vivo
    while(1) {
        vTaskDelay(portMAX_DELAY);
}
}