#include "button.h"

#include "esp_log.h"

#include "freertos/task.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "BUTTON";


/* ============================================================
   CONTROL DEBOUNCE
   ============================================================ */

static volatile uint32_t last_interrupt_time = 0;


/* ============================================================
   ISR BUTTON
   ============================================================ */

static void IRAM_ATTR button_isr_handler(void *arg)
{
    button_t *button = (button_t *)arg;

    uint32_t current_time = xTaskGetTickCountFromISR();


    /* --------------------------------------------------------
       DEBOUNCE
       -------------------------------------------------------- */

    if ((current_time - last_interrupt_time) < pdMS_TO_TICKS(button->debounce_ms))
    {
        return;
    }

    last_interrupt_time = current_time;


    /* --------------------------------------------------------
       NOTIFICAR TASK
       -------------------------------------------------------- */

    BaseType_t high_task_wakeup = pdFALSE;

    vTaskNotifyGiveFromISR(button->task_handle, &high_task_wakeup);

    portYIELD_FROM_ISR(high_task_wakeup);
}


/* ============================================================
   INICIALIZAR BUTTON
   ============================================================ */

void button_init(button_t *button)
{
    /* --------------------------------------------------------
       CONFIG GPIO
       -------------------------------------------------------- */

    gpio_config_t io_conf =
    {
        .pin_bit_mask = (1ULL << button->gpio),

        .mode = GPIO_MODE_INPUT,

        .pull_up_en = GPIO_PULLUP_ENABLE,

        .pull_down_en = GPIO_PULLDOWN_DISABLE,

        .intr_type = button->interrupt_type
    };

    gpio_config(&io_conf);


    /* --------------------------------------------------------
       INSTALAR ISR SERVICE
       -------------------------------------------------------- */

    gpio_install_isr_service(0);


    /* --------------------------------------------------------
       AGREGAR ISR HANDLER
       -------------------------------------------------------- */

    gpio_isr_handler_add(button->gpio, button_isr_handler, button);


    ESP_LOGI(TAG, "Button inicializado GPIO %d", button->gpio);
}


/* ============================================================
   ESPERAR EVENTO BUTTON
   ============================================================ */

bool button_wait_for_press(button_t *button, TickType_t timeout)
{
    if (ulTaskNotifyTake(pdTRUE, timeout))
    {
        return true;
    }

    return false;
}