#include "display.h"

static const uint32_t DISPLAY_PINS_MASK = DSP_ANODES_MASK | DSP_CATHODES_MASK;
static const uint32_t DIGIT_MASKS_MAP[10] = {
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F),
    (1u << DSP_PIN_B) | (1u << DSP_PIN_C),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G)
};
static const uint8_t ANODE_PINS[2] = {DSP_ANODE_1, DSP_ANODE_2};
static volatile uint8_t digit_values[2] = {0, 0};
static uint8_t active_digit_index = 0;
static struct repeating_timer refresh_timer;

static void render_digit(uint8_t anode_pin, uint8_t digit_value) {
    gpio_set_mask(DISPLAY_PINS_MASK);

    gpio_put(anode_pin, 0);
    gpio_clr_mask(DIGIT_MASKS_MAP[digit_value]);
}

static bool refresh_timer_callback(struct repeating_timer *t) {
    (void)t;
    render_digit(ANODE_PINS[active_digit_index], digit_values[active_digit_index]);
    active_digit_index = (active_digit_index + 1) & 1;
    return true;
}

void display_init(void) {
    gpio_set_mask(DISPLAY_PINS_MASK); 
    gpio_set_dir_out_masked(DISPLAY_PINS_MASK);
    gpio_set_function_masked(DISPLAY_PINS_MASK, GPIO_FUNC_SIO);

    add_repeating_timer_ms(-3, refresh_timer_callback, NULL, &refresh_timer);
}

void display_set_number(uint8_t value) {
    digit_values[0] = (value / 10) % 10;
    digit_values[1] = value % 10;
}