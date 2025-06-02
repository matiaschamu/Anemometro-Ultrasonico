#ifndef CHIRP_TRANSMITTER_H
#define CHIRP_TRANSMITTER_H

#include <driver/gpio.h>

// Pines
#define PIN_OUTPUT      GPIO_NUM_32  // señal chirp
#define PIN_COMPLEMENT  GPIO_NUM_33  // señal inversa

// Funciones
void chirp_init();
void chirp_start();

#endif // CHIRP_TRANSMITTER_H
