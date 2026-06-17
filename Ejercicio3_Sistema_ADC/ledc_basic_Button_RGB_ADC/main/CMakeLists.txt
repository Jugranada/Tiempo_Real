idf_component_register(

    SRCS

        "system_rgb_term_pot.c"

        "button/button.c"

        "library_adc_channel/library_adc.c"

        "library_led_RGB/library_led_c.c"

        "state_machine/state_machine.c"

        "thermistor/thermistor.c"

        "temperature_controller/temperature_controller.c"

    INCLUDE_DIRS

        "."

        "button"

        "library_adc_channel"

        "library_led_RGB"

        "state_machine"

        "thermistor"

        "temperature_controller"

    PRIV_REQUIRES

        esp_driver_gpio
        esp_driver_ledc
        esp_adc
        esp_timer
        esp_pm
)