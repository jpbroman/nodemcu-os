#pragma once
#include <stdint.h>
typedef struct { uint32_t period; uint32_t last; void (*cb)(void*); void* arg; int active; } sw_timer_t;
void sw_timer_init(sw_timer_t* t,uint32_t period,void(*cb)(void*),void* arg);
void sw_timer_tick(sw_timer_t* t,uint32_t now);
