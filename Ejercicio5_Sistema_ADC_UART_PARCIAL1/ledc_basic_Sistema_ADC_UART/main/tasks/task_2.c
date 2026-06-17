#include "task_2.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TASK_2";


/* ============================================================
   TAREA RGB TEMPERATURA
   ============================================================ */

void task_2(void *pvParameters)
{
    temperature_controller_t *controller = (temperature_controller_t *)pvParameters;


    /* --------------------------------------------------------
       VALIDAR PUNTERO
       -------------------------------------------------------- */

    if (controller == NULL)
    {
        ESP_LOGE(TAG, "Controller NULL");

        vTaskDelete(NULL);

        return;
    }


    ESP_LOGI(TAG, "Task 2 RGB iniciada");


    while (1)
    {
        /* ----------------------------------------------------
           ACTUALIZAR RGB SEGUN TEMPERATURA
           ---------------------------------------------------- */

        temperature_controller_update_rgb(controller);


        /* ----------------------------------------------------
           DELAY TASK
           ---------------------------------------------------- */

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}