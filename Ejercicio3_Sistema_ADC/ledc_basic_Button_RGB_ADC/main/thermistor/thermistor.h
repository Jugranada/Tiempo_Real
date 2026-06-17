#include <math.h>
#include <stdbool.h>

/* ============================================================
   PARAMETROS DEL TERMISTOR (MODELO 10K)
   ============================================================ */

// Resistencia nominal a 25°C
#define THERMISTOR_R25      10000.0f

// Constante Beta (usar la del datasheet exacto)
#define THERMISTOR_BETA     3434.0f

// Temperatura de referencia (25°C en Kelvin)
#define THERMISTOR_T0       298.15f

/* ============================================================
   PARAMETROS DEL DIVISOR DE VOLTAJE
   ============================================================ */

// Resistencia fija del divisor (recomendada igual a R25)
#define THERMISTOR_R_FIXED  10000.0f

// Voltaje de alimentación del sistema
#define THERMISTOR_VCC      3.3f

/* ============================================================
   FUNCIONES
   ============================================================ */

// Convierte voltaje a resistencia
float thermistor_voltage_to_resistance(float voltage);

// Convierte resistencia a temperatura (°C)
float thermistor_resistance_to_temperature(float resistance);

// Función completa: voltaje → temperatura
float thermistor_get_temperature(float voltage);
