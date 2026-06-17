#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "drv_adc.h"
#include "drv_uart.h"
#include "drv_ledrgb_ledc.h"

#include "button.h"

#include "temperature_controller.h"

#include "task_1.h"
#include "task_2.h"
#include "task_3.h"
#include "task_4.h"


/* ============================================================
   ADC TERMISTOR
   ============================================================ */

#define THERMISTOR_ADC_UNIT            ADC_UNIT_1

#define THERMISTOR_ADC_CHANNEL         ADC_CHANNEL_4

#define THERMISTOR_ADC_ATTENUATION     ADC_ATTEN_DB_12


/* ============================================================
   ADC POTENCIOMETRO
   ============================================================ */

#define POT_ADC_CHANNEL                ADC_CHANNEL_5

#define POT_ADC_ATTENUATION            ADC_ATTEN_DB_12


/* ============================================================
   RGB TEMPERATURA
   ============================================================ */

#define RGB_RED_GPIO                   GPIO_NUM_4
#define RGB_GREEN_GPIO                 GPIO_NUM_2
#define RGB_BLUE_GPIO                  GPIO_NUM_15

#define RGB_PWM_FREQUENCY              (4000)

#define RGB_PWM_TIMER                  LEDC_TIMER_0

#define RGB_PWM_MODE                   LEDC_LOW_SPEED_MODE

#define RGB_PWM_RESOLUTION             LEDC_TIMER_13_BIT


/* ============================================================
   RGB2 UMBRAL
   ============================================================ */

#define RGB2_RED_GPIO                  GPIO_NUM_13
#define RGB2_GREEN_GPIO                GPIO_NUM_16
#define RGB2_BLUE_GPIO                 GPIO_NUM_17

#define RGB2_PWM_FREQUENCY             (4000)

#define RGB2_PWM_TIMER                 LEDC_TIMER_1

#define RGB2_PWM_MODE                  LEDC_LOW_SPEED_MODE

#define RGB2_PWM_RESOLUTION            LEDC_TIMER_13_BIT


/* ============================================================
   BUTTON
   ============================================================ */

#define BUTTON_GPIO                    GPIO_NUM_27

#define BUTTON_DEBOUNCE_MS             (200)


/* ============================================================
   UART
   ============================================================ */

#define UART_PORT                      UART_NUM_0

#define UART_BAUD_RATE                 (115200)


/* ============================================================
   TASK 1
   ============================================================ */

#define TASK_1_STACK_SIZE              (4096)

#define TASK_1_PRIORITY                (5)


/* ============================================================
   TASK 2
   ============================================================ */

#define TASK_2_STACK_SIZE              (4096)

#define TASK_2_PRIORITY                (4)


/* ============================================================
   TASK 3
   ============================================================ */

#define TASK_3_STACK_SIZE              (4096)

#define TASK_3_PRIORITY                (2)


/* ============================================================
   TASK 4
   ============================================================ */

#define TASK_4_STACK_SIZE              (4096)

#define TASK_4_PRIORITY                (3)


/* ============================================================
   APP MAIN
   ============================================================ */

void app_main(void)
{
    /* ========================================================
       ADC UNIT
       ======================================================== */

    static adc_unit_config_t adc1 =
    {
        .unit = THERMISTOR_ADC_UNIT,

        .handle = NULL
    };

    adc_unit_init(&adc1);


    /* ========================================================
       ADC TERMISTOR
       ======================================================== */

    static adc_channel_config_t thermistor_adc =
    {
        .unit = &adc1,

        .channel = THERMISTOR_ADC_CHANNEL,

        .atten = THERMISTOR_ADC_ATTENUATION,

        .calibrated = false,

        .cali_handle = NULL
    };

    adc_channel_init(&thermistor_adc);


    /* ========================================================
       ADC POTENCIOMETRO
       ======================================================== */

    static adc_channel_config_t pot_adc =
    {
        .unit = &adc1,

        .channel = POT_ADC_CHANNEL,

        .atten = POT_ADC_ATTENUATION,

        .calibrated = false,

        .cali_handle = NULL
    };

    adc_channel_init(&pot_adc);


    /* ========================================================
       RGB LED TEMPERATURA
       ======================================================== */

    static led_rgb_t rgb_led_temperature =
    {
        .speed_mode = RGB_PWM_MODE,

        .duty_resolution = RGB_PWM_RESOLUTION,

        .timer = RGB_PWM_TIMER,

        .frequency = RGB_PWM_FREQUENCY,

        .max_duty = (1 << RGB_PWM_RESOLUTION) - 1,


        /* ----------------------------------------------------
           RED
           ---------------------------------------------------- */

        .led_red =
        {
            .gpio_num = RGB_RED_GPIO,

            .channel = LEDC_CHANNEL_0,

            .duty = 0
        },


        /* ----------------------------------------------------
           GREEN
           ---------------------------------------------------- */

        .led_green =
        {
            .gpio_num = RGB_GREEN_GPIO,

            .channel = LEDC_CHANNEL_1,

            .duty = 0
        },


        /* ----------------------------------------------------
           BLUE
           ---------------------------------------------------- */

        .led_blue =
        {
            .gpio_num = RGB_BLUE_GPIO,

            .channel = LEDC_CHANNEL_2,

            .duty = 0
        }
    };

    config_led_rgb(&rgb_led_temperature);


    /* ========================================================
       RGB LED UMBRAL
       ======================================================== */

    static led_rgb_t rgb_led_threshold =
    {
        .speed_mode = RGB2_PWM_MODE,

        .duty_resolution = RGB2_PWM_RESOLUTION,

        .timer = RGB2_PWM_TIMER,

        .frequency = RGB2_PWM_FREQUENCY,

        .max_duty = (1 << RGB2_PWM_RESOLUTION) - 1,


        /* ----------------------------------------------------
           RED
           ---------------------------------------------------- */

        .led_red =
        {
            .gpio_num = RGB2_RED_GPIO,

            .channel = LEDC_CHANNEL_3,

            .duty = 0
        },


        /* ----------------------------------------------------
           GREEN NO USADO
           ---------------------------------------------------- */

        .led_green =
        {
            .gpio_num = RGB2_GREEN_GPIO,

            .channel = LEDC_CHANNEL_4,

            .duty = 0
        },


        /* ----------------------------------------------------
           BLUE NO USADO
           ---------------------------------------------------- */

        .led_blue =
        {
            .gpio_num = RGB2_BLUE_GPIO,

            .channel = LEDC_CHANNEL_5,

            .duty = 0
        }
    };

    config_led_rgb(&rgb_led_threshold);


    /* ========================================================
       UART
       ======================================================== */

    static uart_controller_t uart =
    {
        .uart_num = UART_PORT,

        .baud_rate = UART_BAUD_RATE
    };

    uart_controller_init(&uart);


    /* ========================================================
       TEMPERATURE CONTROLLER
       ======================================================== */

    static temperature_controller_t temp_controller;

    temperature_controller_init(
        &temp_controller,
        &thermistor_adc,
        &uart,
        &rgb_led_temperature,
        &pot_adc,
        &rgb_led_threshold
    );


    /* ========================================================
       BUTTON
       ======================================================== */

    static button_t button =
    {
        .gpio = BUTTON_GPIO,

        .interrupt_type = GPIO_INTR_NEGEDGE,

        .debounce_ms = BUTTON_DEBOUNCE_MS,

        .task_handle = NULL
    };


    /* ========================================================
       TASK 3 PARAMS
       ======================================================== */

    static task_3_params_t task3_params =
    {
        .controller = &temp_controller,

        .button = &button
    };


    /* ========================================================
       TASK 1
       ======================================================== */

    xTaskCreate(task_1, "task_1", TASK_1_STACK_SIZE, &temp_controller, TASK_1_PRIORITY, NULL);


    /* ========================================================
       TASK 2
       ======================================================== */

    xTaskCreate(task_2, "task_2", TASK_2_STACK_SIZE, &temp_controller, TASK_2_PRIORITY, NULL);


    /* ========================================================
       TASK 3
       ======================================================== */

    xTaskCreate(task_3, "task_3", TASK_3_STACK_SIZE, &task3_params, TASK_3_PRIORITY, &button.task_handle);


    /* ========================================================
       TASK 4
       ======================================================== */

    xTaskCreate(task_4, "task_4", TASK_4_STACK_SIZE, &temp_controller, TASK_4_PRIORITY, NULL);


    /* ========================================================
       BUTTON INIT
       ======================================================== */

    button_init(&button);
}