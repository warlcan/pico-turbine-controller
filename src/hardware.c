#include "hardware.h"

static const uint32_t DSP_ANODE_MASK = (1u << DSP_ANODE_1) | (1u << DSP_ANODE_2);
static const uint32_t DSP_CATHODE_MASK = 
                    (1u << DSP_PIN_A) | (1u << DSP_PIN_B) | (1u << DSP_PIN_C) | 
                    (1u << DSP_PIN_D) | (1u << DSP_PIN_E) | (1u << DSP_PIN_F) | 
                    (1u << DSP_PIN_G);

static void gpio_mask_init(uint32_t mask){
    gpio_set_mask(mask); 
    gpio_set_dir_out_masked(mask);
    gpio_set_function_masked(mask, GPIO_FUNC_SIO);
}

void init_hardware(){
    gpio_mask_init(DSP_ANODE_MASK);
    gpio_mask_init(DSP_CATHODE_MASK);
}