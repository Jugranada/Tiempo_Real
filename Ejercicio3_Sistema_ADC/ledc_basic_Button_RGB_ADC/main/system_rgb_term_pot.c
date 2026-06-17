#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "library_led_c.h"
#include "library_adc.h"

#include "button.h"
#include "state_machine.h"

#include "temperature_controller.h"


/* ============================================================
   DEFINES
   ============================================================ */

/* ============================================================
   SUBSISTEMA 1
   RGB MANUAL + POTENCIOMETRO
   ============================================================ */

/* -------------------------
   LED RGB
   ------------------------- */

#define RGB1_RED_GPIO                  GPIO_NUM_13
#define RGB1_GREEN_GPIO                GPIO_NUM_12
#define RGB1_BLUE_GPIO                 GPIO_NUM_14

#define RGB1_PWM_FREQUENCY             (4000)

#define RGB1_PWM_TIMER                 LEDC_TIMER_0

#define RGB1_PWM_MODE                  LEDC_LOW_SPEED_MODE

#define RGB1_PWM_RESOLUTION            LEDC_TIMER_13_BIT


/* -------------------------
   ADC POTENCIOMETRO
   ------------------------- */

#define POT_ADC_UNIT                   ADC_UNIT_1

#define POT_ADC_CHANNEL                ADC_CHANNEL_5

#define POT_ADC_ATTENUATION            ADC_ATTEN_DB_12


/* ============================================================
   SUBSISTEMA 2
   TERMISTOR + RGB AUTOMATICO
   ============================================================ */

/* -------------------------
   LED RGB TEMPERATURA
   ------------------------- */

#define RGB2_RED_GPIO                  GPIO_NUM_15
#define RGB2_GREEN_GPIO                GPIO_NUM_2
#define RGB2_BLUE_GPIO                 GPIO_NUM_4

#define RGB2_PWM_FREQUENCY             (4000)

#define RGB2_PWM_TIMER                 LEDC_TIMER_1

#define RGB2_PWM_MODE                  LEDC_LOW_SPEED_MODE

#define RGB2_PWM_RESOLUTION            LEDC_TIMER_13_BIT


/* -------------------------
   ADC TERMISTOR
   ------------------------- */

#define THERMISTOR_ADC_UNIT            ADC_UNIT_1

#define THERMISTOR_ADC_CHANNEL         ADC_CHANNEL_4

#define THERMISTOR_ADC_ATTENUATION     ADC_ATTEN_DB_12


/* ============================================================
   FREERTOS
   ============================================================ */

#define STATE_QUEUE_LENGTH             (10)

#define STATE_QUEUE_ITEM_SIZE          sizeof(uint32_t)

#define STATE_MACHINE_STACK_SIZE       (4096)

#define STATE_MACHINE_PRIORITY         (5)

#define TEMP_CONTROLLER_STACK_SIZE     (4096)

#define TEMP_CONTROLLER_PRIORITY       (5)


/* ============================================================
   APP MAIN
   ============================================================ */

void app_main(void)
{
    /* ========================================================
       CREAR COLA
       ======================================================== */

    QueueHandle_t state_queue = xQueueCreate(STATE_QUEUE_LENGTH, STATE_QUEUE_ITEM_SIZE);


    /* ========================================================
       ADC UNIT 1
       ======================================================== */

    static adc_unit_config_t adc1 = {

        .unit = ADC_UNIT_1,

        .handle = NULL
    };

    adc_unit_init(&adc1);


    /* ========================================================
       SUBSISTEMA 1
       RGB MANUAL
       ======================================================== */

    static led_rgb_t rgb_led_manual = {

        .speed_mode = RGB1_PWM_MODE,

        .duty_resolution = RGB1_PWM_RESOLUTION,

        .timer = RGB1_PWM_TIMER,

        .frequency = RGB1_PWM_FREQUENCY,

        .led_red = {
            .gpio_num = RGB1_RED_GPIO,
            .channel = LEDC_CHANNEL_0,
            .duty = 0
        },

        .led_green = {
            .gpio_num = RGB1_GREEN_GPIO,
            .channel = LEDC_CHANNEL_1,
            .duty = 0
        },

        .led_blue = {
            .gpio_num = RGB1_BLUE_GPIO,
            .channel = LEDC_CHANNEL_2,
            .duty = 0
        }
    };

    config_led_rgb(&rgb_led_manual);


    /* ========================================================
       ADC POTENCIOMETRO
       ======================================================== */

    static adc_channel_config_t potentiometer_adc = {

        .unit = &adc1,

        .channel = POT_ADC_CHANNEL,

        .atten = POT_ADC_ATTENUATION,

        .calibrated = false,

        .cali_handle = NULL
    };

    adc_channel_init(&potentiometer_adc);


    /* ========================================================
       BOTON
       ======================================================== */

    button_init(state_queue);


    /* ========================================================
       MAQUINA DE ESTADOS
       ======================================================== */

    state_machine_init(state_queue, &potentiometer_adc, &rgb_led_manual);


    /* ========================================================
       CREAR TAREA SISTEMA 1
       ======================================================== */

    xTaskCreate(state_machine_task, "state_machine_task", STATE_MACHINE_STACK_SIZE, NULL, STATE_MACHINE_PRIORITY, NULL);


    /* ========================================================
       SUBSISTEMA 2
       RGB AUTOMATICO TEMPERATURA
       ======================================================== */

    static led_rgb_t rgb_led_temperature = {

        .speed_mode = RGB2_PWM_MODE,

        .duty_resolution = RGB2_PWM_RESOLUTION,

        .timer = RGB2_PWM_TIMER,

        .frequency = RGB2_PWM_FREQUENCY,

        .led_red = {
            .gpio_num = RGB2_RED_GPIO,
            .channel = LEDC_CHANNEL_3,
            .duty = 0
        },

        .led_green = {
            .gpio_num = RGB2_GREEN_GPIO,
            .channel = LEDC_CHANNEL_4,
            .duty = 0
        },

        .led_blue = {
            .gpio_num = RGB2_BLUE_GPIO,
            .channel = LEDC_CHANNEL_5,
            .duty = 0
        }
    };

    config_led_rgb(&rgb_led_temperature);


    /* ========================================================
       ADC TERMISTOR
       ======================================================== */

    static adc_channel_config_t thermistor_adc = {

        .unit = &adc1,

        .channel = THERMISTOR_ADC_CHANNEL,

        .atten = THERMISTOR_ADC_ATTENUATION,

        .calibrated = false,

        .cali_handle = NULL
    };

    adc_channel_init(&thermistor_adc);


    /* ========================================================
       CONTROLADOR TEMPERATURA
       ======================================================== */

    static temperature_controller_t temp_controller;

    temperature_controller_init(&temp_controller, &thermistor_adc, &rgb_led_temperature);


    /* ========================================================
       CREAR TAREA SISTEMA 2
       ======================================================== */

    xTaskCreate(temperature_controller_task, "temperature_controller_task", TEMP_CONTROLLER_STACK_SIZE, &temp_controller, TEMP_CONTROLLER_PRIORITY, NULL);
}