/* LEDC (LED Controller) basic example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/
#include <stdio.h>
#include "driver/ledc.h"
#include "esp_err.h"
#include "library_led_c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LEDC_TIMER              LEDC_TIMER_0
#define LEDC_MODE               LEDC_LOW_SPEED_MODE
#define LEDC_OUTPUT_IO          (5) // Define the output GPIO
#define LEDC_CHANNEL            LEDC_CHANNEL_0
#define LEDC_CHANNEL_G          LEDC_CHANNEL_1
#define LEDC_CHANNEL_B          LEDC_CHANNEL_2
#define LEDC_DUTY_RES           LEDC_TIMER_13_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY               (4096) // Set duty to 50%. (2 ** 13) * 50% = 4096
#define LEDC_FREQUENCY          (4000) // Frequency in Hertz. Set frequency at 4 kHz
#define LED_RGB_1_RED_GPIO       (4)
#define LED_RGB_1_GREEN_GPIO     (5)
#define LED_RGB_1_BLUE_GPIO      (6)

/* Warning:
 * For ESP32, ESP32S2, ESP32S3, ESP32C3, ESP32C2, ESP32C6, ESP32H2 (rev < 1.2), ESP32P4 targets,
 * when LEDC_DUTY_RES selects the maximum duty resolution (i.e. value equal to SOC_LEDC_TIMER_BIT_WIDTH),
 * 100% duty cycle is not reachable (duty cannot be set to (2 ** SOC_LEDC_TIMER_BIT_WIDTH)).
 */


void app_main(void)
{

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
        .frequency = 4000,
        .speed_mode = LEDC_LOW_SPEED_MODE
    };
    config_led_rgb(&led_rgb1);

    while(1) {

        set_led_rgb_percentage_given_values(&led_rgb1, 50, 50, 50);
        vTaskDelay(2000 / portTICK_PERIOD_MS);

        set_led_rgb_percentage_given_values(&led_rgb1, 100, 0, 0);
        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
        
}