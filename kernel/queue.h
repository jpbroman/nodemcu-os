#pragma once
#include <stdint.h>
#define QUEUE_SIZE 8
typedef struct { int head,tail,count; uint8_t buf[QUEUE_SIZE]; } queue_t;
void queue_init(queue_t* q);
int queue_push(queue_t* q,uint8_t v);
int queue_pop(queue_t* q,uint8_t* v);
