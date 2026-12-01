#pragma once
#include <stdint.h>
void hal_init(void);
void hal_timer_init(uint32_t hz);

/* Millisekundstid för icke-blockerande tasks. */
void hal_millis_init(void);
uint32_t hal_millis(void);

/* Korta kritiska sektioner, t.ex. seriell utskrift mellan tasks. */
uint32_t hal_irq_save(void);
void hal_irq_restore(uint32_t state);

void hal_gpio_write(int pin, int val);

/* digital I/O */
int hal_pin_read(int pin);
void hal_pin_mode(int pin, int mode);

/* serial I/O */
void hal_serial_init(uint32_t baud);
int hal_serial_read(void);
void hal_serial_write(char c);

/* EEPROM */
uint8_t hal_eeprom_read(int addr);
void hal_eeprom_write(int addr, uint8_t val);

/* simple web server (ESP8266) */
void hal_webserver_start(int port);
void hal_webserver_stop(void);

/* millis timer */
uint32_t hal_millis(void);
void hal_millis_init(void);
