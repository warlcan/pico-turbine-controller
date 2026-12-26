#include "pico/stdlib.h"
#include "display.h"
#include "encoder.h"

uint8_t value = 0;

int main(){
    stdio_init_all();
    display_init();
    encoder_init();

    while (true)
    {
        value = encoder_get_value();
        display_set_number(value);
    }
}