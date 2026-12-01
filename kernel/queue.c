#include "queue.h"
void queue_init(queue_t* q){ q->head=q->tail=q->count=0; }
int queue_push(queue_t* q,uint8_t v){ if(q->count==QUEUE_SIZE) return -1; q->buf[q->tail++]=v; q->tail%=QUEUE_SIZE; q->count++; return 0; }
int queue_pop(queue_t* q,uint8_t* v){ if(q->count==0) return -1; *v=q->buf[q->head++]; q->head%=QUEUE_SIZE; q->count--; return 0; }
