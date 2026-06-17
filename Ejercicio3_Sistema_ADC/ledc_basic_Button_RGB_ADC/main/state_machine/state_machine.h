#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include <stdbool.h>

#include "library_adc.h"
#include "library_led_c.h"

/* ============================================================
   DEFINICION DE ESTADOS DEL SISTEMA
   ============================================================ */

typedef enum {
    STATE_CONFIG_RED = 0,
    STATE_CONFIG_GREEN,
    STATE_CONFIG_BLUE,
    STATE_SHOW_COMBINED
} system_state_t;

/* ============================================================
   FUNCIONES 
   ============================================================ */

/**
 * @brief Inicializa la maquina de estados.
 * @param queue Cola desde donde recibirá eventos del botón.
 */
void state_machine_init(QueueHandle_t queue, adc_channel_config_t *adc_channel, led_rgb_t *led_rgb);

/**
 * @brief Tarea principal de la maquina de estados.
 *        Debe ejecutarse como tarea FreeRTOS.
 */
void state_machine_task(void *pvParameters);

/**
 * @brief Retorna el estado actual.
 */
system_state_t state_machine_get_state(void);
