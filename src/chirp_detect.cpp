#include "chirp_detect.h"
#include <driver/i2s.h>
#include <esp32-hal-adc.h>
#include <Arduino.h>

#define SAMPLE_RATE 200000       // 200 kHz
#define NUM_SAMPLES 20000        // total samples
#define ADC_INPUT ADC1_CHANNEL_6 // GPIO34, por ejemplo

// Buffer para guardar datos
uint16_t *samples;

void setupADCviaI2S()
{
    // Reservar memoria dinámicamente en el heap (40 KB)
    samples = (uint16_t *)malloc(NUM_SAMPLES * sizeof(uint16_t));
    if (!samples)
    {
        Serial.println("Error: no se pudo reservar memoria.");
        while (1)
            ;
    }
    Serial.printf("samples apunta a: %p\n", samples);

    // Configurar ADC1 para el canal correspondiente
    // analogReadResolution(12);
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(ADC_INPUT, ADC_ATTEN_DB_0); // Sin atenuación

    // Configurar I2S
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX | I2S_MODE_ADC_BUILT_IN),
        .sample_rate = SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S_MSB,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 4,
        .dma_buf_len = 1024,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0};

    esp_err_t err = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    if (err != ESP_OK)
    {
        Serial.printf("Error instalando I2S driver: %d\n", err);
        while (1)
            ;
    }

    i2s_set_adc_mode(ADC_UNIT_1, ADC_INPUT);
    // Habilitar el ADC

    esp_err_t err1 = i2s_adc_enable(I2S_NUM_0);
    if (err1 != ESP_OK)
    {
        const char *msg = esp_err_to_name(err1); // Devuelve una cadena tipo "ESP_ERR_INVALID_ARG"
        Serial.printf("Error en i2s_adc_enable: %d (%s)\n", err1, msg);
        while (1)
            ; // Detener ejecución para depuración
    }
    else
    {
        Serial.println("i2s_adc_enable OK");
    }
}

void readSamples()
{
    size_t bytes_read;
    digitalWrite(25, HIGH);

    esp_err_t err = i2s_read(I2S_NUM_0, (void *)samples, NUM_SAMPLES * sizeof(uint16_t), &bytes_read, portMAX_DELAY);

    digitalWrite(25, LOW);

    if (err != ESP_OK)
    {
        Serial.printf("Error en i2s_read: %s\n", esp_err_to_name(err));
        return;
    }

    uint32_t sum = 0;
    uint16_t min_val = 0x0FFF; // Valor máximo posible de 12 bits
    uint16_t max_val = 0x0000;
    int num_valid_samples = bytes_read / sizeof(uint16_t);

    /* if (num_valid_samples >= 2)
    {
        uint16_t sample0 = samples[0] & 0x0FFF;
        uint16_t sample1 = samples[1] & 0x0FFF;
        Serial.printf("Primeras muestras: %d, %d\n", sample0, sample1);
    } */
    
    for (int i = 0; i < num_valid_samples; ++i)
    {
        uint16_t sample = samples[i] & 0x0FFF; // Extraer 12 bits del ADC
         Serial.printf("%d\n", sample);
        sum += sample;

        if (sample < min_val)
            min_val = sample;
        if (sample > max_val)
            max_val = sample;
    }

    //float average = (float)sum / num_valid_samples;

    //Serial.printf("ADC (%d muestras): Promedio = %.2f | Mínimo = %d | Máximo = %d | bytes = %d\n", num_valid_samples, average, min_val, max_val, num_valid_samples);
}