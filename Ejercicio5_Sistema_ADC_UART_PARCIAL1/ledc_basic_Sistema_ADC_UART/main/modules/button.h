#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>

#include "driver/gpio.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


/* ============================================================
   ESTRUCTURA BUTTON
   ============================================================ */

typedef struct
{
    gpio_num_t gpio;

    gpio_int_type_t interrupt_type;

    uint32_t debounce_ms;

    TaskHandle_t task_handle;

} button_t;


/* ============================================================
   FUNCIONES
   ============================================================ */

/* ------------------------------------------------------------
   Inicializar button
   ------------------------------------------------------------ */
void button_init(button_t *button);


/* ------------------------------------------------------------
   Obtener evento button
   ------------------------------------------------------------ */
bool button_wait_for_press(button_t *button, TickType_t timeout);


#endif