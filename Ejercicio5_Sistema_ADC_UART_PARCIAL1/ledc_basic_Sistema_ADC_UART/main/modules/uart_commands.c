#include "uart_commands.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "UART_COMMANDS";


/* ============================================================
   PROCESAR COMANDO UART
   ============================================================ */

bool uart_commands_process(temperature_controller_t *controller, const char *command)
{
    /* --------------------------------------------------------
       VALIDAR PUNTEROS
       -------------------------------------------------------- */

    if (controller == NULL || command == NULL)
    {
        return false;
    }


    /* --------------------------------------------------------
       COMANDO:
       SET_PERIOD_TEMP_X
       -------------------------------------------------------- */

    if (strncmp(command, "SET_PERIOD_TEMP_", 16) == 0)
    {
        int seconds = atoi(&command[16]);

        if (seconds > 0)
        {
            temperature_controller_set_period(controller, seconds);

            ESP_LOGI(TAG, "Nuevo periodo temperatura: %d s", seconds);

            return true;
        }

        return false;
    }


    /* --------------------------------------------------------
       COMANDO:
       SET_UNIT_TEMP_C
       -------------------------------------------------------- */

    if (strcmp(command, "SET_UNIT_TEMP_C") == 0)
    {
        temperature_controller_set_unit(controller, TEMP_UNIT_CELSIUS);

        return true;
    }


    /* --------------------------------------------------------
       COMANDO:
       SET_UNIT_TEMP_F
       -------------------------------------------------------- */

    if (strcmp(command, "SET_UNIT_TEMP_F") == 0)
    {
        temperature_controller_set_unit(controller, TEMP_UNIT_FAHRENHEIT);

        return true;
    }


    /* --------------------------------------------------------
       COMANDO:
       SET_UNIT_TEMP_K
       -------------------------------------------------------- */

    if (strcmp(command, "SET_UNIT_TEMP_K") == 0)
    {
        temperature_controller_set_unit(controller, TEMP_UNIT_KELVIN);

        return true;
    }


    /* ========================================================
       COMANDOS RGB - RED RANGE
       ======================================================== */

    if (strncmp(command, "SET_RED_MIN_", 12) == 0)
    {
        float value = atof(&command[12]);

        temperature_controller_set_red_min(controller, value);

        ESP_LOGI(TAG, "Nuevo RED MIN: %.2f", value);

        return true;
    }


    if (strncmp(command, "SET_RED_MAX_", 12) == 0)
    {
        float value = atof(&command[12]);

        temperature_controller_set_red_max(controller, value);

        ESP_LOGI(TAG, "Nuevo RED MAX: %.2f", value);

        return true;
    }


    /* ========================================================
       COMANDOS RGB - GREEN RANGE
       ======================================================== */

    if (strncmp(command, "SET_GREEN_MIN_", 14) == 0)
    {
        float value = atof(&command[14]);

        temperature_controller_set_green_min(controller, value);

        ESP_LOGI(TAG, "Nuevo GREEN MIN: %.2f", value);

        return true;
    }


    if (strncmp(command, "SET_GREEN_MAX_", 14) == 0)
    {
        float value = atof(&command[14]);

        temperature_controller_set_green_max(controller, value);

        ESP_LOGI(TAG, "Nuevo GREEN MAX: %.2f", value);

        return true;
    }


    /* ========================================================
       COMANDOS RGB - BLUE RANGE
       ======================================================== */

    if (strncmp(command, "SET_BLUE_MIN_", 13) == 0)
    {
        float value = atof(&command[13]);

        temperature_controller_set_blue_min(controller, value);

        ESP_LOGI(TAG, "Nuevo BLUE MIN: %.2f", value);

        return true;
    }


    if (strncmp(command, "SET_BLUE_MAX_", 13) == 0)
    {
        float value = atof(&command[13]);

        temperature_controller_set_blue_max(controller, value);

        ESP_LOGI(TAG, "Nuevo BLUE MAX: %.2f", value);

        return true;
    }


    /* ========================================================
       COMANDOS INTENSIDAD RED
       ======================================================== */

    if (strncmp(command, "SET_INT_RED_", 12) == 0)
    {
        float intensity = atof(&command[12]);

        temperature_controller_set_red_intensity(controller, intensity);

        ESP_LOGI(TAG, "Nueva intensidad RED: %.2f", intensity);

        return true;
    }


    /* ========================================================
       COMANDOS INTENSIDAD GREEN
       ======================================================== */

    if (strncmp(command, "SET_INT_GREEN_", 14) == 0)
    {
        float intensity = atof(&command[14]);

        temperature_controller_set_green_intensity(controller, intensity);

        ESP_LOGI(TAG, "Nueva intensidad GREEN: %.2f", intensity);

        return true;
    }


    /* ========================================================
       COMANDOS INTENSIDAD BLUE
       ======================================================== */

    if (strncmp(command, "SET_INT_BLUE_", 13) == 0)
    {
        float intensity = atof(&command[13]);

        temperature_controller_set_blue_intensity(controller, intensity);

        ESP_LOGI(TAG, "Nueva intensidad BLUE: %.2f", intensity);

        return true;
    }


    /* ========================================================
       COMANDO:
       READ_UMBRAL
       ======================================================== */

    if (strcmp(command, "READ_UMBRAL") == 0)
    {
        char buffer[64];

        float threshold = temperature_controller_get_threshold(controller);

        snprintf(buffer, sizeof(buffer), "Umbral actual: %.2f\r\n", threshold);

        uart_controller_write(controller->uart, buffer);

        ESP_LOGI(TAG, "READ_UMBRAL -> %.2f", threshold);

        return true;
    }


    /* --------------------------------------------------------
       COMANDO INVALIDO
       -------------------------------------------------------- */

    ESP_LOGI(TAG, "Comando invalido: %s", command);

    return false;
}