#pragma once
#include <stdint.h>
#define POOL_SIZE 16
typedef struct { uint8_t buf[POOL_SIZE]; int used; } mempool_t;
void* mempool_alloc(mempool_t* p);
void mempool_free(mempool_t* p,void* ptr);
