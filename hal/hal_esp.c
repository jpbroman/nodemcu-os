#include "hal.h"
#include <esp8266.h>
void hal_pin_mode(int pin, int mode){
    if(mode) GPIO_OUT |= (1<<pin); else GPIO_OUT &= ~(1<<pin);
}
int hal_pin_read(int pin){ return (GPIO_IN >> pin) & 1; }
void hal_gpio_write(int pin, int val){ if(val) GPIO_OUT_SET = (1<<pin); else GPIO_OUT_CLEAR = (1<<pin); }
