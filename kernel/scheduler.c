#include "os.h"
#include "hal/hal.h"
#define MAX_TASKS 8
static os_task_t tasks[MAX_TASKS];
static int current=-1, ntasks=0;
volatile uint8_t *os_current_sp=0, *os_next_sp=0;
int os_task_create(task_fn_t fn,void*arg,uint8_t*stack,uint32_t sz,int priority){
    if(ntasks>=MAX_TASKS) return -1;
    tasks[ntasks].fn=fn; tasks[ntasks].arg=arg; tasks[ntasks].sp=stack+sz; tasks[ntasks].active=1; tasks[ntasks].priority=priority;
    return ntasks++;
}
static int pick_next(void){ int b=-1; for(int i=0;i<ntasks;i++){ if(!tasks[i].active) continue; if(b==-1||tasks[i].priority>tasks[b].priority) b=i;} return b;}
void os_start(void){ hal_timer_init(1000); current=pick_next(); tasks[current].fn(tasks[current].arg); }
void os_yield(void){ int n=pick_next(); if(n!=current){ os_current_sp=tasks[current].sp; os_next_sp=tasks[n].sp; current=n; } }
