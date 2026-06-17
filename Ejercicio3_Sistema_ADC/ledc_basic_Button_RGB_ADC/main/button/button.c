#include "button.h"
#include "freertos/queue.h"
#include "esp_log.h"

static QueueHandle_t button_queue = NULL;

/* ============================
   ISR DEL BOTON + DEBOUNCE
   ============================ */

static uint32_t last_interrupt_time = 0;

static void IRAM_ATTR button_isr_handler(void *arg)
{
    uint32_t current_time = xTaskGetTickCountFromISR();

    if ((current_time - last_interrupt_time) > pdMS_TO_TICKS(200))
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        uint32_t event = 1;

        xQueueSendFromISR(button_queue,&event,&xHigherPriorityTaskWoken);

        last_interrupt_time = current_time;

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/* ============================
   INICIALIZACION
   ============================ */

void button_init(QueueHandle_t queue)
{
    button_queue = queue;

    // Configurar GPIO
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };

    gpio_config(&io_conf);

    // Instalar servicio de interrupciones
    gpio_install_isr_service(0);

    // Registrar ISR
    gpio_isr_handler_add(BUTTON_GPIO,button_isr_handler,NULL);
}

/* ============================
   OBTENER COLA
   ============================ */

QueueHandle_t button_get_queue(void)
{
    return button_queue;
}