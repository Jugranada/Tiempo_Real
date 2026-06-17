#include "library_adc.h"

#include "esp_log.h"


/* ============================================================
   TAG DEBUG
   ============================================================ */

static const char *TAG = "ADC_DRIVER";


/* ============================================================
   FUNCION: Inicializar ADC UNIT
   ============================================================ */

void adc_unit_init(adc_unit_config_t *adc_unit)
{
    adc_oneshot_unit_init_cfg_t init_config = {

        .unit_id = adc_unit->unit,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_unit->handle));

    ESP_LOGI(TAG, "ADC unit inicializada");
}


/* ============================================================
   FUNCION: Inicializar canal ADC
   ============================================================ */

void adc_channel_init(adc_channel_config_t *adc)
{
    /* --------------------------------------------------------
       CONFIGURAR CANAL ADC
       -------------------------------------------------------- */

    adc_oneshot_chan_cfg_t config = {

        .atten = adc->atten,

        .bitwidth = ADC_RESOLUTION,
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc->unit->handle, adc->channel,&config));


    /* --------------------------------------------------------
       CONFIGURAR CALIBRACION
       -------------------------------------------------------- */

    adc->calibrated = false;

    adc->cali_handle = NULL;


#if ADC_CALI_SCHEME_CURVE_FITTING_SUPPORTED || ADC_CALI_SCHEME_LINE_FITTING_SUPPORTED

    adc->calibrated = true;


#if ADC_CALI_SCHEME_CURVE_FITTING_SUPPORTED

    adc_cali_curve_fitting_config_t cali_config = {

        .unit_id = adc->unit->unit,

        .chan = adc->channel,

        .atten = adc->atten,

        .bitwidth = ADC_RESOLUTION,
    };

    if (
        adc_cali_create_scheme_curve_fitting(
            &cali_config,
            &adc->cali_handle
        ) != ESP_OK
    )
    {
        adc->calibrated = false;
    }

#elif ADC_CALI_SCHEME_LINE_FITTING_SUPPORTED

    adc_cali_line_fitting_config_t cali_config = {

        .unit_id = adc->unit->unit,

        .atten = adc->atten,

        .bitwidth = ADC_RESOLUTION,
    };

    if (adc_cali_create_scheme_line_fitting(&cali_config, &adc->cali_handle) != ESP_OK)
    {
        adc->calibrated = false;
    }

#endif
#endif

    ESP_LOGI(TAG, "Canal ADC inicializado");
}


/* ============================================================
   FUNCION: Leer ADC RAW
   ============================================================ */

int adc_channel_read_raw(adc_channel_config_t *adc)
{
    int raw = 0;

    ESP_ERROR_CHECK(adc_oneshot_read(adc->unit->handle,adc->channel,&raw));

    return raw;
}


/* ============================================================
   FUNCION: Leer voltaje (mV)
   ============================================================ */

int adc_channel_read_voltage(adc_channel_config_t *adc)
{
    int raw = 0;

    int voltage = 0;

    ESP_ERROR_CHECK(adc_oneshot_read(adc->unit->handle, adc->channel, &raw));

    if (adc->calibrated)
    {
        ESP_ERROR_CHECK(
            adc_cali_raw_to_voltage(adc->cali_handle, raw, &voltage));
    }

    return voltage;
}


/* ============================================================
   FUNCION: ADC RAW -> DUTY PWM
   ============================================================ */

uint32_t adc_raw_to_duty(uint32_t adc_raw,uint32_t pwm_max)
{
    return (adc_raw * pwm_max) / ADC_MAX_VALUE;
}