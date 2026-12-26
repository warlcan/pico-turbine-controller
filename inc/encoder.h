#ifndef ENCODER_H
#define ENCODER_H

#include "pico/stdlib.h"
#include "config.h"

void encoder_init(void);
void encoder_irq_handler(uint gpio, uint32_t events);
int32_t encoder_get_value(void);

#endif