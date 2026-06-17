#ifndef LIBRARY_ADC_H
#define LIBRARY_ADC_H

#include <stdint.h>
#include <stdbool.h>

#include "esp_adc/adc_oneshot.h"

#include "esp_adc/adc_cali.h"

#include "esp_adc/adc_cali_scheme.h"


/* ============================================================
   DEFINES
   ============================================================ */

#define ADC_RESOLUTION         ADC_BITWIDTH_12

#define ADC_MAX_VALUE          4095


/* ============================================================
   ESTRUCTURA ADC UNIT
   ============================================================ */

typedef struct
{
    adc_unit_t unit;

    adc_oneshot_unit_handle_t handle;

} adc_unit_config_t;


/* ============================================================
   ESTRUCTURA ADC CHANNEL
   ============================================================ */

typedef struct
{
    adc_unit_config_t *unit;

    adc_channel_t channel;

    adc_atten_t atten;

    bool calibrated;

    adc_cali_handle_t cali_handle;

} adc_channel_config_t;


/* ============================================================
   FUNCIONES ADC UNIT
   ============================================================ */

void adc_unit_init(adc_unit_config_t *adc_unit);


/* ============================================================
   FUNCIONES ADC CHANNEL
   ============================================================ */

void adc_channel_init(adc_channel_config_t *adc);

int adc_channel_read_raw(adc_channel_config_t *adc);

int adc_channel_read_voltage(adc_channel_config_t *adc);


/* ============================================================
   UTILIDADES
   ============================================================ */

uint32_t adc_raw_to_duty(uint32_t adc_raw,uint32_t pwm_max);

#endif