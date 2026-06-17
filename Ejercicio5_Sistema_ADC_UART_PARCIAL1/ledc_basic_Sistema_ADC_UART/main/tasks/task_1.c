#include "task_1.h"

#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "temperature_controller.h"
#include "uart_commands.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TASK_1";


/* ============================================================
   TAREA PRINCIPAL
   ============================================================ */

void task_1(void *pvParameters)
{
    temperature_controller_t *controller = (temperature_controller_t *)pvParameters;


    /* --------------------------------------------------------
       BUFFER UART
       -------------------------------------------------------- */

    uint8_t rx_buffer[128];


    /* --------------------------------------------------------
       CONTROL TIEMPO
       -------------------------------------------------------- */

    TickType_t last_print_tick = xTaskGetTickCount();


    /* ========================================================
       LOOP PRINCIPAL
       ======================================================== */

    while (1)
    {
        /* ----------------------------------------------------
           LIMPIAR BUFFER
           ---------------------------------------------------- */

        memset(rx_buffer, 0, sizeof(rx_buffer));


        /* ----------------------------------------------------
           LEER UART
           ---------------------------------------------------- */

        int len = uart_controller_read(controller->uart, rx_buffer, sizeof(rx_buffer) - 1, 10);


        /* ----------------------------------------------------
           PROCESAR COMANDOS UART
           ---------------------------------------------------- */

        if (len > 0)
        {
            /* -----------------------------------------------
               TERMINAR STRING
               ----------------------------------------------- */

            rx_buffer[len] = '\0';


            /* -----------------------------------------------
               ELIMINAR '\n'
               ----------------------------------------------- */

            char *newline = strchr((char *)rx_buffer, '\n');

            if (newline != NULL)
            {
                *newline = '\0';
            }


            /* -----------------------------------------------
               ELIMINAR '\r'
               ----------------------------------------------- */

            char *carriage = strchr((char *)rx_buffer, '\r');

            if (carriage != NULL)
            {
                *carriage = '\0';
            }


            /* -----------------------------------------------
               FLUSH UART
               ----------------------------------------------- */

            uart_controller_flush(controller->uart);


            /* -----------------------------------------------
               DEBUG
               ----------------------------------------------- */

            ESP_LOGI(TAG, "UART RX: %s", rx_buffer);


            /* -----------------------------------------------
               PROCESAR COMANDO
               ----------------------------------------------- */

            uart_commands_process(controller, (char *)rx_buffer);
        }


        /* ----------------------------------------------------
           CONTROL DE TIEMPO DE IMPRESION
           ---------------------------------------------------- */

        TickType_t current_tick = xTaskGetTickCount();


        if ((current_tick - last_print_tick) >= pdMS_TO_TICKS(controller->print_period_ms))
        {
            /* ------------------------------------------------
               LEER TEMPERATURA
               ------------------------------------------------ */

            temperature_controller_get_temperature(controller);


            /* ------------------------------------------------
               IMPRIMIR TEMPERATURA
               ------------------------------------------------ */

            temperature_controller_print(controller);


            /* ------------------------------------------------
               ACTUALIZAR TIEMPO
               ------------------------------------------------ */

            last_print_tick = current_tick;
        }


        /* ----------------------------------------------------
           PEQUEÑO DELAY
           ---------------------------------------------------- */

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}