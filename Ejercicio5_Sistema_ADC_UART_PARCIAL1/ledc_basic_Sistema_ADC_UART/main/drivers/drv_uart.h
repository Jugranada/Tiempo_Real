#ifndef DRV_UART_H
#define DRV_UART_H

/* ============================================================
   LIBRERIAS
   ============================================================ */

#include <stdint.h>

#include "driver/uart.h"

#include "esp_err.h"


/* ============================================================
   DEFINES
   ============================================================ */

#define UART_BUFFER_SIZE         (128)


/* ============================================================
   ESTRUCTURA UART
   ============================================================ */

typedef struct
{
    uart_port_t uart_num;

    int baud_rate;

} uart_controller_t;


/* ============================================================
   FUNCIONES
   ============================================================ */

/* ------------------------------------------------------------
   Inicializar UART
   ------------------------------------------------------------ */
void uart_controller_init(uart_controller_t *uart);

/* ------------------------------------------------------------
   Leer datos UART
   ------------------------------------------------------------ */
int uart_controller_read(uart_controller_t *uart, uint8_t *data, uint32_t length, uint32_t timeout_ms);

/* ------------------------------------------------------------
   Enviar datos UART
   ------------------------------------------------------------ */
void uart_controller_write(uart_controller_t *uart, const char *text);

/* ------------------------------------------------------------
   Limpiar buffer UART
   ------------------------------------------------------------ */
void uart_controller_flush(uart_controller_t *uart);


#endif