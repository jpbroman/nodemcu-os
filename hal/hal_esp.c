#include "hal.h"
#include <esp8266.h>
void hal_pin_mode(int pin, int mode){
    if(mode) GPIO_OUT |= (1<<pin); else GPIO_OUT &= ~(1<<pin);
}
int hal_pin_read(int pin){ return (GPIO_IN >> pin) & 1; }
void hal_gpio_write(int pin, int val){ if(val) GPIO_OUT_SET = (1<<pin); else GPIO_OUT_CLEAR = (1<<pin); }

void hal_serial_init(int baud){ (void)baud; }
int hal_serial_read(void){ return -1; }
void hal_serial_write(char c){ (void)c; }

uint8_t hal_eeprom_read(int addr){ (void)addr; return 0; }
void hal_eeprom_write(int addr, uint8_t val){ (void)addr; (void)val; }

void hal_webserver_start(int port){ (void)port; }
void hal_webserver_stop(void){}

void hal_init(void){}
void hal_timer_init(uint32_t hz){ (void)hz; }
