#include "Arduino.h"
#include "driver/ledc.h"

const int pulsePin = 32;  // GPIO32
const int pulsePin2 = 33; // GPIO33
const int marcaPin = 25;  // GPIO25

hw_timer_t *timer = NULL;
volatile int countPulses = 0;
volatile bool timerActivo = false;
volatile int statusISR = 0;

void IRAM_ATTR onTimer();

void setup()
{
  pinMode(pulsePin, OUTPUT);
  pinMode(pulsePin2, OUTPUT);
  pinMode(marcaPin, OUTPUT);

  ledc_timer_config_t ledc_timer = {
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .duty_resolution = LEDC_TIMER_8_BIT,
      .timer_num = LEDC_TIMER_0,
      .freq_hz = 39600,
      .clk_cfg = LEDC_AUTO_CLK};

  ledc_timer_config_t ledc_timer2 = {
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .duty_resolution = LEDC_TIMER_8_BIT,
      .timer_num = LEDC_TIMER_1,
      .freq_hz = 39600,
      .clk_cfg = LEDC_AUTO_CLK};

  ledc_timer_config(&ledc_timer);

  asm("nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop; nop;");

  ledc_timer_config(&ledc_timer2);

  ledc_channel_config_t ledc_channel1 = {
      .gpio_num = pulsePin,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_0,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_0,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 0}};
  ledc_channel_config(&ledc_channel1);

  ledc_channel_config_t ledc_channel2 = {
      .gpio_num = pulsePin2,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_1,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_0,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 1 // Señal invertida por hardware
      }};
  ledc_channel_config(&ledc_channel2);

  // Establecer el ciclo de trabajo para ambos canales
  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, 128);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);

  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1, 128);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1);

  Serial.begin(115200);

  // Configurar el temporizador
  timer = timerBegin(0, 2, true);              // Timer 0, prescaler 80, contador hacia arriba
  timerAttachInterrupt(timer, &onTimer, true); // Vincular la función de interrupción
  timerAlarmWrite(timer, 504, true);           // Alarma cada 100ms (100000us)
  // timerAlarmDisable(timer);
  timerAlarmEnable(timer);
}

void IRAM_ATTR onTimer()
{
  // digitalWrite(marcaPin, HIGH);
  // delayMicroseconds(5);
  // digitalWrite(marcaPin, LOW);

  if (timerActivo == true)
  {
    if (digitalRead(pulsePin) == false)
    {
      // digitalWrite(pulsePin, HIGH);
      // digitalWrite(pulsePin2, LOW);
    }
    else
    {
      // digitalWrite(pulsePin, LOW);
      // digitalWrite(pulsePin2, HIGH);
    }
    //     statusISR = 1;
    ++countPulses;
  }
  else
  {
    //     //timerEnd(timer);
    //     timerAlarmDisable(timer);
    //     timerAlarmDisable(timer);
    //     timerAlarmDisable(timer);
    // digitalWrite(pulsePin, LOW);
    // digitalWrite(pulsePin2, LOW);
    //     statusISR = 2;
  }

  if (countPulses == 40)
  {
    countPulses = 0;
    timerActivo = false;
    //     statusISR = 3;
  }
}

void loop()
{

  // if (timerActivo == false)
  //{
  Serial.println("timer desactivado");
  Serial.println("Espera 3seg");
  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, 0);
  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1, 256);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1);

  // timerAlarmDisable(timer);
  delay(100);
  // timerRestart(timer);
  timerActivo = true;
  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, 128);
  ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1, 128);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
  ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_1);

  delayMicroseconds(985);

  ledc_channel_config_t ledc_channel1 = {
      .gpio_num = pulsePin,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_0,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_1,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 0}};

  ledc_channel_config_t ledc_channel2 = {
      .gpio_num = pulsePin2,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_1,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_1,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 1}};

  ledc_channel_config(&ledc_channel1);
  ledc_channel_config(&ledc_channel2);

  delay(10);


  ledc_channel1 = {
      .gpio_num = pulsePin,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_0,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_0,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 0}};

  ledc_channel2 = {
      .gpio_num = pulsePin2,
      .speed_mode = LEDC_HIGH_SPEED_MODE,
      .channel = LEDC_CHANNEL_1,
      .intr_type = LEDC_INTR_DISABLE,
      .timer_sel = LEDC_TIMER_0,
      .duty = 128,
      .hpoint = 0,
      .flags = {
          .output_invert = 1 // Señal invertida por hardware
      }};

  ledc_channel_config(&ledc_channel1);
  ledc_channel_config(&ledc_channel2);

  delay(5);
  // timerAlarmEnable(timer);
  // Serial.println("timer activado");
  // timerAlarmEnable(timer);
  Serial.println("timer Activado");
  //}
  // Serial.print("status isr - ");
  // Serial.print(countPulses);
  // Serial.print(" - ");
  // Serial.println(statusISR);
  // delay(1);
}
