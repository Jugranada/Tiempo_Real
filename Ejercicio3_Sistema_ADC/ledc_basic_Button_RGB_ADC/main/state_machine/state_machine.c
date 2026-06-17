#include "state_machine.h"

#include "freertos/task.h"
#include "freertos/queue.h"

#include "library_adc.h"
#include "library_led_c.h"


/* ============================================================
   VARIABLES INTERNAS
   ============================================================ */

// Estado actual del sistema
static system_state_t current_state = STATE_CONFIG_RED;

// Cola de eventos
static QueueHandle_t state_queue = NULL;

// Referencias a periféricos
static adc_channel_config_t *adc = NULL;
static led_rgb_t *rgb = NULL;

// Valores duty almacenados
static uint32_t red_duty = 0;
static uint32_t green_duty = 0;
static uint32_t blue_duty = 0;


/* ============================================================
   INICIALIZACION
   ============================================================ */

void state_machine_init(QueueHandle_t queue, adc_channel_config_t *adc_channel,led_rgb_t *led_rgb)
{
    // Guardar cola
    state_queue = queue;

    // Guardar referencias
    adc = adc_channel;
    rgb = led_rgb;

    // Estado inicial
    current_state = STATE_CONFIG_RED;
}


/* ============================================================
   OBTENER ESTADO ACTUAL
   ============================================================ */

system_state_t state_machine_get_state(void)
{
    return current_state;
}


/* ============================================================
   TAREA PRINCIPAL
   ============================================================ */

void state_machine_task(void *pvParameters)
{
    uint32_t event;

    uint32_t adc_raw;
    uint32_t duty;

    while (1)
    {
        /* ====================================================
           LEER ADC
           ==================================================== */

        adc_raw = adc_channel_read_raw(adc);

        // Convertir ADC -> PWM
        duty = adc_raw_to_duty(adc_raw,(1 << rgb->duty_resolution) - 1);


        /* ====================================================
           MAQUINA DE ESTADOS
           ==================================================== */

        switch (current_state)
        {
            /* ------------------------------------------------
               CONFIGURAR ROJO
               ------------------------------------------------ */
            case STATE_CONFIG_RED:

                red_duty = duty;

                set_led_rgb_values(rgb,red_duty,0,0);

                break;


            /* ------------------------------------------------
               CONFIGURAR VERDE
               ------------------------------------------------ */
            case STATE_CONFIG_GREEN:

                green_duty = duty;

                set_led_rgb_values(rgb,0,green_duty,0);

                break;


            /* ------------------------------------------------
               CONFIGURAR AZUL
               ------------------------------------------------ */
            case STATE_CONFIG_BLUE:

                blue_duty = duty;

                set_led_rgb_values(rgb,0,0,blue_duty);

                break;


            /* ------------------------------------------------
               MOSTRAR RGB COMBINADO
               ------------------------------------------------ */
            case STATE_SHOW_COMBINED:

                set_led_rgb_values(rgb,red_duty,green_duty,blue_duty);

                break;

            default:
                break;
        }


        /* ====================================================
           REVISAR EVENTOS
           ==================================================== */

        if (xQueueReceive(state_queue, &event, 10))
        {
            current_state++;

            if (current_state > STATE_SHOW_COMBINED)
            {
                current_state = STATE_CONFIG_RED;
            }
        }


        /* ====================================================
           DELAY
           ==================================================== */

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}