#include "chirp_transmitter.h"
#include <driver/rmt.h>
#include <Arduino.h>

// Parámetros
#define F_START 39000.0f
#define F_END 41000.0f
#define MAX_CYCLES 2000
#define NUM_ITEMS (MAX_CYCLES * 2)
#define CLK_DIV 1 // 80 MHz / 1 = 80 MHz → 1 tick = 12.5 ns

#define CHANNEL_A RMT_CHANNEL_0
#define CHANNEL_B RMT_CHANNEL_1

static rmt_item32_t items_a[NUM_ITEMS];
static rmt_item32_t items_b[NUM_ITEMS];

void chirp_init()
{
    // Canal A - GPIO32
    rmt_config_t configA;
    configA.rmt_mode = RMT_MODE_TX;
    configA.channel = CHANNEL_A;
    configA.gpio_num = PIN_OUTPUT;
    configA.mem_block_num = 1;
    configA.clk_div = CLK_DIV;
    configA.tx_config.loop_en = false;
    configA.tx_config.carrier_en = false;
    configA.tx_config.idle_output_en = true;
    configA.tx_config.idle_level = RMT_IDLE_LEVEL_LOW;
    configA.tx_config.carrier_level = RMT_CARRIER_LEVEL_HIGH;

    rmt_config(&configA);
    rmt_driver_install(CHANNEL_A, 0, 0);

    // Canal B - GPIO33
    rmt_config_t configB = configA;
    configB.channel = CHANNEL_B;
    configB.gpio_num = PIN_COMPLEMENT;

    rmt_config(&configB);
    rmt_driver_install(CHANNEL_B, 0, 0);
}

void chirp_start()
{
    for (int i = 0; i < MAX_CYCLES; ++i)
    {
        float f = F_START + (F_END - F_START) * ((float)i / (MAX_CYCLES - 1));
        float half_period_ticks_float = 1 / (2*f*0.0000000125f);  // en ticks float
        uint16_t half_period_ticks = (uint16_t)(half_period_ticks_float); // en ticks de 12.5 ns

        int idx = i;

        // Canal A: onda cuadrada chirp
        items_a[idx].duration0 = half_period_ticks;
        items_a[idx].level0 = 1;
        items_a[idx].duration1 = half_period_ticks;
        items_a[idx].level1 = 0;

        // Canal B: señal inversa exacta
        items_b[idx].duration0 = half_period_ticks;
        items_b[idx].level0 = 1;
        items_b[idx].duration1 = half_period_ticks;
        items_b[idx].level1 = 0;
    }

    // Preparar ambos canales
    rmt_write_items(CHANNEL_A, items_a, NUM_ITEMS, false);
    rmt_write_items(CHANNEL_B, items_b, NUM_ITEMS, false);

    // Iniciar ambos en paralelo
    rmt_tx_start(CHANNEL_A, true);
    rmt_tx_start(CHANNEL_B, true);

 
}
