#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include <stdbool.h>

/* ============================
   CONFIGURACION DEL BOTON
   ============================ */

#define BUTTON_GPIO    GPIO_NUM_27   // Cambiar según conexión
#define BUTTON_ACTIVE_LEVEL  0            // Si es pull-up (activo en LOW)

/* ============================
   FUNCIONES
   ============================ */

// Inicializa el botón y recibe la cola donde enviará eventos
void button_init(QueueHandle_t queue);

// Devuelve la cola asociada (opcional)
QueueHandle_t button_get_queue(void);
