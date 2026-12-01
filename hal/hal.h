#pragma once
#include <stdint.h>
void hal_init(void);
void hal_timer_init(uint32_t hz);
void hal_gpio_write(int pin, int val);

/* digital I/O */
int hal_pin_read(int pin);
void hal_pin_mode(int pin, int mode);
