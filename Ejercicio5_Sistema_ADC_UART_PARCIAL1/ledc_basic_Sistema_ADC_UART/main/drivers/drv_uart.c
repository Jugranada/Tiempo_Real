#include "drv_uart.h"

#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "UART_DRIVER";


/* ============================================================
   INICIALIZAR UART
   ============================================================ */

void uart_controller_init(uart_controller_t *uart)
{
    /* --------------------------------------------------------
       CONFIGURACION UART
       -------------------------------------------------------- */

    uart_config_t uart_config = {

        .baud_rate = uart->baud_rate,

        .data_bits = UART_DATA_8_BITS,

        .parity = UART_PARITY_DISABLE,

        .stop_bits = UART_STOP_BITS_1,

        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,

        .source_clk = UART_SCLK_DEFAULT
    };


    /* --------------------------------------------------------
       INSTALAR DRIVER UART
       -------------------------------------------------------- */

    ESP_ERROR_CHECK(uart_driver_install(uart->uart_num, UART_BUFFER_SIZE * 2, UART_BUFFER_SIZE * 2, 0, NULL, 0));


    /* --------------------------------------------------------
       CONFIGURAR PARAMETROS UART
       -------------------------------------------------------- */

    ESP_ERROR_CHECK(uart_param_config(uart->uart_num, &uart_config));


    /* --------------------------------------------------------
       CONFIGURAR PINES UART
       -------------------------------------------------------- */

    ESP_ERROR_CHECK(uart_set_pin(uart->uart_num, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));


    /* --------------------------------------------------------
       LIMPIAR BUFFER UART
       -------------------------------------------------------- */

    uart_flush(uart->uart_num);


    /* --------------------------------------------------------
       DEBUG
       -------------------------------------------------------- */

    ESP_LOGI(TAG, "UART inicializada correctamente");
}

int uart_controller_read(uart_controller_t *uart, uint8_t *data, uint32_t length, uint32_t timeout_ms)
{
    return uart_read_bytes(uart->uart_num, data, length, pdMS_TO_TICKS(20));
}

/* ============================================================
   ENVIAR DATOS UART
   ============================================================ */

void uart_controller_write(uart_controller_t *uart, const char *text)
{
    uart_write_bytes(uart->uart_num, text, strlen(text));
}




/* ============================================================
   LIMPIAR BUFFER UART
   ============================================================ */

void uart_controller_flush(uart_controller_t *uart)
{
    uart_flush(uart->uart_num);
}