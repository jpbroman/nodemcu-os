#pragma once
#include <stdint.h>
typedef struct { volatile uint32_t flags; } event_t;
void event_init(event_t* e);
void event_set(event_t* e,uint32_t mask);
void event_clear(event_t* e,uint32_t mask);
uint32_t event_wait(event_t* e,uint32_t mask);
