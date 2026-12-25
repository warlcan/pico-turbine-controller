#include "display.h"

static const uint32_t digit_map_masks[10] = {
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F), // 0
    (1u << DSP_PIN_B) | (1u << DSP_PIN_C),                                                                                 // 1
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_G),                     // 2
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_G),                     // 3
    (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),                                         // 4
    (1u << DSP_PIN_A) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G),                     // 5
    (1u << DSP_PIN_A) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G), // 6
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C),                                                             // 7
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G), // 8
    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | (1u << DSP_PIN_D) | (1u << DSP_PIN_F) | (1u << DSP_PIN_G)  // 9
};

static void display_element_digit(uint8_t anode_pin, uint8_t element_digit) {
    gpio_set_mask(DSP_ANODES_MASK);
    gpio_set_mask(DSP_CATHODES_MASK);

    gpio_put(anode_pin, 0);
    gpio_clr_mask(digit_map_masks[element_digit]);
}

void display_digit(uint8_t digit) {
    uint8_t element_digits[2];
    element_digits[0] = (digit / 10) % 10;
    element_digits[1] = digit % 10;

    display_element_digit(DSP_ANODE_1, element_digits[0]);
    sleep_ms(1);
    display_element_digit(DSP_ANODE_2, element_digits[1]);
    sleep_ms(1);
}