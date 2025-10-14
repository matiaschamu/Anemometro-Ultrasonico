#include <Arduino.h>
#include "chirp_transmitter.h"
#include "chirp_detect.h"

void setup()
{
  Serial.begin(115200);
  pinMode(25, OUTPUT);     // D25 como salida
  digitalWrite(25, LOW);   // Inicialmente en bajo

  chirp_init();

  setupADCviaI2S();
  Serial.println("Adc configurado");
  delay(100); // Esperar que estabilice

  Serial.println("Sistema listo");
}

void loop()
{
  chirp_start();

  //readSamples();

  delay(100); // Repetir cada medio segundo
}
