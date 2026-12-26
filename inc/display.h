#ifndef DISPLAY_H
#define DISPLAY_H

#include "pico/stdlib.h"

#include "config.h"

void display_init(void);
void display_set_number(uint8_t number);

#endif