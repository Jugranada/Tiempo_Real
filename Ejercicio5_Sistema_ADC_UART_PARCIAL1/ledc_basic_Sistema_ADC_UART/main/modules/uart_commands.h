#ifndef UART_COMMANDS_H
#define UART_COMMANDS_H

#include <stdbool.h>

#include "temperature_controller.h"


/* ============================================================
   FUNCIONES
   ============================================================ */

/* ------------------------------------------------------------
   Procesar comando UART
   ------------------------------------------------------------ */
bool uart_commands_process(temperature_controller_t *controller, const char *command);


#endif