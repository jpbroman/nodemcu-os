#pragma once
#include <stdint.h>
#include <stddef.h>
typedef void (*task_fn_t)(void*);
void os_init(void);
int os_task_create(task_fn_t fn, void* arg, uint8_t* stack, uint32_t stack_size, int priority);
void os_start(void);
void os_yield(void);
void os_sleep_ms(uint32_t ms);
