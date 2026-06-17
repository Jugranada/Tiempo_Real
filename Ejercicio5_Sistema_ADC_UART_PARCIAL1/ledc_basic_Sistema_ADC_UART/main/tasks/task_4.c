/* ============================================================
   task_4.c
   ============================================================ */

#include "task_4.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TASK_4";


/* ============================================================
   TASK 4
   ============================================================ */

void task_4(void *pvParameters)
{
    temperature_controller_t *controller = (temperature_controller_t *)pvParameters;


    ESP_LOGI(TAG, "Task 4 iniciada");


    while (1)
    {
        /* ----------------------------------------------------
           ACTUALIZAR UMBRAL DESDE POTENCIOMETRO
           ---------------------------------------------------- */

        temperature_controller_update_red_threshold(controller);


        /* ----------------------------------------------------
           ACTUALIZAR LED RED RGB2
           ---------------------------------------------------- */

        temperature_controller_update_red2(controller);


        /* ----------------------------------------------------
           DELAY
           ---------------------------------------------------- */

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}