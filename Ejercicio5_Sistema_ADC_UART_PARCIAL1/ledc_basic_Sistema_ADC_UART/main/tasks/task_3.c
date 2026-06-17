#include "task_3.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TASK_3";


/* ============================================================
   TASK 3
   ============================================================ */

void task_3(void *pvParameters)
{
    task_3_params_t *params = (task_3_params_t *)pvParameters;


    /* --------------------------------------------------------
       OBTENER ESTRUCTURAS
       -------------------------------------------------------- */

    temperature_controller_t *controller = params->controller;

    button_t *button = params->button;


    ESP_LOGI(TAG, "Task 3 iniciada");


    while (1)
    {
        /* ----------------------------------------------------
           ESPERAR EVENTO BUTTON
           ---------------------------------------------------- */

        if (button_wait_for_press(button, portMAX_DELAY))
        {
            /* ------------------------------------------------
               CAMBIAR UNIDAD
               ------------------------------------------------ */

            temperature_controller_next_unit(controller);


            ESP_LOGI(TAG, "Button pressed -> cambio unidad");
        }
    }
}