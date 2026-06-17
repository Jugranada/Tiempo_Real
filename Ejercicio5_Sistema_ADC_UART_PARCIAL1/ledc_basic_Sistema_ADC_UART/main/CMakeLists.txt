idf_component_register(

    SRCS

        "system.c"

        "drivers/drv_uart.c"
        "drivers/drv_adc.c"
        "drivers/drv_ledrgb_ledc.c"

        "modules/thermistor.c"
        "modules/temperature_units.c"
        "modules/temperature_controller.c"
        "modules/uart_commands.c"
        "modules/button.c"

        "tasks/task_1.c"
        "tasks/task_2.c"
        "tasks/task_3.c"
        "tasks/task_4.c"

    INCLUDE_DIRS

        "."

        "drivers"

        "modules"

        "tasks"

    PRIV_REQUIRES

        esp_driver_gpio
        esp_driver_ledc
        esp_driver_uart
        esp_adc
        esp_timer
        esp_pm
)