#ifndef TASK_3_H
#define TASK_3_H

#include "temperature_controller.h"

#include "button.h"


/* ============================================================
   ESTRUCTURA TASK 3
   ============================================================ */

typedef struct
{
    temperature_controller_t *controller;

    button_t *button;

} task_3_params_t;


/* ============================================================
   FUNCION TASK 3
   ============================================================ */

void task_3(void *pvParameters);


#endif