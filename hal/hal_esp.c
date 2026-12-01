#include "hal.h"
#include <esp8266.h>
#include <ets_sys.h>
#include <user_interface.h>

void hal_pin_mode(int pin, int mode){
    if(mode) GPIO_OUT |= (1<<pin); else GPIO_OUT &= ~(1<<pin);
}

int hal_pin_read(int pin){ return (GPIO_IN >> pin) & 1; }

void hal_gpio_write(int pin, int val){
    if(val) GPIO_OUT_SET = (1<<pin); else GPIO_OUT_CLEAR = (1<<pin);
}

void hal_serial_init(uint32_t baud){
    if(baud == 0) return;
    uint32_t cpu_hz = (uint32_t)system_get_cpu_freq() * 1000000UL;
    uart_div_modify(0, cpu_hz / baud);
}

int hal_serial_read(void){ return -1; }

void hal_serial_write(char c){
    ets_putc(c);
}

uint8_t hal_eeprom_read(int addr){ (void)addr; return 0; }
void hal_eeprom_write(int addr, uint8_t val){ (void)addr; (void)val; }

void hal_webserver_start(int port){ (void)port; }
void hal_webserver_stop(void){}

void hal_init(void){}

void hal_millis_init(void){
    system_timer_reinit();
}

uint32_t hal_millis(void){
    return system_get_time() / 1000UL;
}

uint32_t hal_irq_save(void){
    return ets_intr_lock();
}

void hal_irq_restore(uint32_t state){
    ets_intr_unlock(state);
}

/* Bevaras för API-kompatibilitet; den preemptiva schedulern använder FRC1. */
void hal_timer_init(uint32_t hz){ (void)hz; }

static uint32_t millis_count=0;
void hal_millis_init(void){}
uint32_t hal_millis(void){ return millis_count++; }
