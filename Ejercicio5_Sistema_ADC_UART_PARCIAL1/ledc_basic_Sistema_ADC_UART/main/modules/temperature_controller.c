#include "temperature_controller.h"

#include <stdio.h>

#include "esp_log.h"

#include "thermistor.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "TEMP_CONTROLLER";


/* ============================================================
   INICIALIZACION
   ============================================================ */

void temperature_controller_init(temperature_controller_t *controller, adc_channel_config_t *adc, uart_controller_t *uart, led_rgb_t *rgb_led, adc_channel_config_t *pot_adc, led_rgb_t *rgb_led_2)
{
    controller->adc = adc;

    controller->uart = uart;

    controller->rgb_led = rgb_led;


    /* --------------------------------------------------------
       TAREA 4
       -------------------------------------------------------- */

    controller->pot_adc = pot_adc;

    controller->rgb_led_2 = rgb_led_2;

    controller->red_threshold = 0.0f;


    /* --------------------------------------------------------
       ESTADO TEMPERATURA
       -------------------------------------------------------- */

    controller->temperature = 0.0f;


    /* --------------------------------------------------------
       CONFIGURACION DEFAULT
       -------------------------------------------------------- */

    controller->unit = TEMP_UNIT_CELSIUS;

    controller->print_period_ms = 5000;


    /* --------------------------------------------------------
       RGB DEFAULT
       -------------------------------------------------------- */

    controller->rgb_config.red.min = 30.0f;

    controller->rgb_config.red.max = 100.0f;

    controller->rgb_config.green.min = 20.0f;

    controller->rgb_config.green.max = 29.9f;

    controller->rgb_config.blue.min = -50.0f;

    controller->rgb_config.blue.max = 19.9f;

    controller->rgb_config.red_intensity = 1.0f;

    controller->rgb_config.green_intensity = 1.0f;

    controller->rgb_config.blue_intensity = 1.0f;


    ESP_LOGI(TAG, "Temperature Controller inicializado");
}


/* ============================================================
   OBTENER TEMPERATURA
   ============================================================ */

float temperature_controller_get_temperature(temperature_controller_t *controller)
{
    int voltage_mv = adc_channel_read_voltage(controller->adc);

    float voltage = ((float)voltage_mv) / 1000.0f;

    float temperature = thermistor_get_temperature(voltage);

    controller->temperature = temperature;

    return temperature;
}


/* ============================================================
   IMPRIMIR TEMPERATURA
   ============================================================ */

void temperature_controller_print(temperature_controller_t *controller)
{
    char buffer[128];

    float converted_temperature = temperature_convert(controller->temperature, controller->unit);

    snprintf(buffer, sizeof(buffer), "Temperatura: %.2f %s\r\n", converted_temperature, temperature_unit_to_string(controller->unit));

    uart_controller_write(controller->uart, buffer);

    ESP_LOGI(TAG, "%s", buffer);
}


/* ============================================================
   ACTUALIZAR RGB TAREA 2
   ============================================================ */

void temperature_controller_update_rgb(temperature_controller_t *controller)
{
    float temp = controller->temperature;

    float red = 0.0f;

    float green = 0.0f;

    float blue = 0.0f;


    /* --------------------------------------------------------
       RED
       -------------------------------------------------------- */

    if ((temp >= controller->rgb_config.red.min) && (temp <= controller->rgb_config.red.max))
    {
        red = controller->rgb_config.red_intensity;
    }


    /* --------------------------------------------------------
       GREEN
       -------------------------------------------------------- */

    if ((temp >= controller->rgb_config.green.min) && (temp <= controller->rgb_config.green.max))
    {
        green = controller->rgb_config.green_intensity;
    }


    /* --------------------------------------------------------
       BLUE
       -------------------------------------------------------- */

    if ((temp >= controller->rgb_config.blue.min) && (temp <= controller->rgb_config.blue.max))
    {
        blue = controller->rgb_config.blue_intensity;
    }


    /* --------------------------------------------------------
       ACTUALIZAR RGB
       -------------------------------------------------------- */

    set_led_rgb_intensity(controller->rgb_led, red, green, blue);
}


/* ============================================================
   CAMBIAR UNIDAD
   ============================================================ */

void temperature_controller_set_unit(temperature_controller_t *controller, temperature_unit_t unit)
{
    controller->unit = unit;

    ESP_LOGI(TAG, "Nueva unidad: %s", temperature_unit_to_string(unit));
}


/* ============================================================
   CAMBIAR PERIODO
   ============================================================ */

void temperature_controller_set_period(temperature_controller_t *controller, uint32_t seconds)
{
    if (seconds == 0)
    {
        return;
    }

    controller->print_period_ms = seconds * 1000;

    ESP_LOGI(TAG, "Nuevo periodo: %lu segundos", seconds);
}


/* ============================================================
   CAMBIAR UNIDAD CICLICA
   ============================================================ */

void temperature_controller_next_unit(temperature_controller_t *controller)
{
    controller->unit = temperature_next_unit(controller->unit);

    ESP_LOGI(TAG, "Nueva unidad boton -> %s", temperature_unit_to_string(controller->unit));
}


/* ============================================================
   RED RANGE
   ============================================================ */

void temperature_controller_set_red_min(temperature_controller_t *controller, float value)
{
    controller->rgb_config.red.min = value;

    ESP_LOGI(TAG, "RED MIN -> %.2f", value);
}


void temperature_controller_set_red_max(temperature_controller_t *controller, float value)
{
    controller->rgb_config.red.max = value;

    ESP_LOGI(TAG, "RED MAX -> %.2f", value);
}


/* ============================================================
   GREEN RANGE
   ============================================================ */

void temperature_controller_set_green_min(temperature_controller_t *controller, float value)
{
    controller->rgb_config.green.min = value;

    ESP_LOGI(TAG, "GREEN MIN -> %.2f", value);
}


void temperature_controller_set_green_max(temperature_controller_t *controller, float value)
{
    controller->rgb_config.green.max = value;

    ESP_LOGI(TAG, "GREEN MAX -> %.2f", value);
}


/* ============================================================
   BLUE RANGE
   ============================================================ */

void temperature_controller_set_blue_min(temperature_controller_t *controller, float value)
{
    controller->rgb_config.blue.min = value;

    ESP_LOGI(TAG, "BLUE MIN -> %.2f", value);
}


void temperature_controller_set_blue_max(temperature_controller_t *controller, float value)
{
    controller->rgb_config.blue.max = value;

    ESP_LOGI(TAG, "BLUE MAX -> %.2f", value);
}


/* ============================================================
   RED INTENSITY
   ============================================================ */

void temperature_controller_set_red_intensity(temperature_controller_t *controller, float intensity)
{
    if (intensity < 0.0f) intensity = 0.0f;

    if (intensity > 1.0f) intensity = 1.0f;

    controller->rgb_config.red_intensity = intensity;

    ESP_LOGI(TAG, "RED INTENSITY -> %.2f", intensity);
}


/* ============================================================
   GREEN INTENSITY
   ============================================================ */

void temperature_controller_set_green_intensity(temperature_controller_t *controller, float intensity)
{
    if (intensity < 0.0f) intensity = 0.0f;

    if (intensity > 1.0f) intensity = 1.0f;

    controller->rgb_config.green_intensity = intensity;

    ESP_LOGI(TAG, "GREEN INTENSITY -> %.2f", intensity);
}


/* ============================================================
   BLUE INTENSITY
   ============================================================ */

void temperature_controller_set_blue_intensity(temperature_controller_t *controller, float intensity)
{
    if (intensity < 0.0f) intensity = 0.0f;

    if (intensity > 1.0f) intensity = 1.0f;

    controller->rgb_config.blue_intensity = intensity;

    ESP_LOGI(TAG, "BLUE INTENSITY -> %.2f", intensity);
}


/* ============================================================
   TAREA 4 - ACTUALIZAR UMBRAL
   ============================================================ */

void temperature_controller_update_red_threshold(temperature_controller_t *controller)
{
    if (controller == NULL) return;

    if (controller->pot_adc == NULL) return;

    int voltage_mv = adc_channel_read_voltage(controller->pot_adc);

    float threshold = ((float)voltage_mv / 3300.0f) * 100.0f;

    if (threshold < 0.0f) threshold = 0.0f;

    if (threshold > 100.0f) threshold = 100.0f;

    controller->red_threshold = threshold;
}


/* ============================================================
   TAREA 4 - ACTUALIZAR RGB2
   ============================================================ */

void temperature_controller_update_red2(temperature_controller_t *controller)
{
    if (controller == NULL) return;

    if (controller->rgb_led_2 == NULL) return;

    float intensity = controller->red_threshold / 100.0f;

    if (intensity < 0.0f) intensity = 0.0f;

    if (intensity > 1.0f) intensity = 1.0f;

    uint32_t duty = (uint32_t)(intensity * controller->rgb_led_2->max_duty);

    set_led_red(controller->rgb_led_2, duty);
}


/* ============================================================
   TAREA 4 - SET THRESHOLD
   ============================================================ */

void temperature_controller_set_threshold(temperature_controller_t *controller, float value)
{
    if (value < 0.0f) value = 0.0f;

    if (value > 100.0f) value = 100.0f;

    controller->red_threshold = value;

    ESP_LOGI(TAG, "Nuevo threshold RED: %.2f", value);
}


/* ============================================================
   TAREA 4 - GET THRESHOLD
   ============================================================ */

float temperature_controller_get_threshold(temperature_controller_t *controller)
{
    return controller->red_threshold;
}