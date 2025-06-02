#include <Arduino.h>
#include "chirp_transmitter.h"

void setup() {
    Serial.begin(115200);
    chirp_init();
    Serial.println("Sistema listo");
}

void loop() {
    chirp_start();
    delay(100);  // Repetir cada medio segundo
}
