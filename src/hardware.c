#include "hardware.h"

static void gpio_mask_init(uint32_t mask){
    gpio_set_mask(mask); 
    gpio_set_dir_out_masked(mask);
    gpio_set_function_masked(mask, GPIO_FUNC_SIO);
}

void init_hardware(){
    gpio_mask_init(DSP_ANODES_MASK);
    gpio_mask_init(DSP_CATHODES_MASK);
}