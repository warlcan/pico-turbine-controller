#include "encoder.h"

volatile int8_t  encoder_value  = 0;
volatile int8_t  edge_accum     = 0;
volatile uint8_t last_enc_state = 0;

const int8_t enc_states[16] = {
    0,-1, 1, 0, 
    1, 0, 0,-1, 
   -1, 0, 0, 1, 
    0, 1,-1, 0
};

void encoder_init(void) {
    gpio_init(ENC_PIN_A); gpio_set_dir(ENC_PIN_A, GPIO_IN); gpio_pull_up(ENC_PIN_A);
    gpio_init(ENC_PIN_B); gpio_set_dir(ENC_PIN_B, GPIO_IN); gpio_pull_up(ENC_PIN_B);

    gpio_set_irq_enabled_with_callback(ENC_PIN_A, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, &encoder_irq_handler);
    gpio_set_irq_enabled(ENC_PIN_B, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true);
}

void encoder_irq_handler(uint gpio, uint32_t events) {
    uint8_t a = gpio_get(ENC_PIN_A);
    uint8_t b = gpio_get(ENC_PIN_B);
    uint8_t state = (a << 1) | b;
    uint8_t idx = (last_enc_state << 2) | state;
    int8_t delta = enc_states[idx];
    last_enc_state = state;

    if (delta == 0) return;
    edge_accum += delta;

    if (edge_accum >= 4) {
        if (encoder_value < 99) encoder_value += 1;
        edge_accum = 0;
    } else if (edge_accum <= -4) {
        if (encoder_value > 0) encoder_value -= 1;
        edge_accum = 0;
    }
}
uint8_t encoder_get_value(void) {
    int8_t v = encoder_value;
    if (v < 0)  v = 0;
    if (v > 99) v = 99;
    return v;
}
