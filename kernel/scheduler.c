#include "os.h"
#include "hal/hal.h"
#include "../arch/esp8266/xtensa_context.h"
#include "../arch/esp8266/xtensa_timer.h"
#include <ets_sys.h>
#include <user_interface.h>
#include <string.h>

#define MAX_TASKS 8
#define TASK_RUNNING 1
#define TASK_READY 2
#define TASK_SLEEPING 3
#define TASK_FINISHED 4

typedef struct {
    XtensaContext ctx;
    uint8_t *stack;
    uint32_t stack_size;
    task_fn_t fn;
    void *arg;
    int priority;
    int state;
    uint32_t wake_ms;
    uint32_t wait_ticks;
} os_task_t;

static os_task_t tasks[MAX_TASKS + 1];
static os_task_t *ready[MAX_TASKS + 1];
static int ready_count = 0;
static int current = -1;
static int ntasks = 0;
static int main_saved = 0;

static void task_trampoline(void *arg);
static void os_task_exit(void);

static void add_to_ready(os_task_t *task){
    if(task == NULL) return;
    for(int i = 0; i < ready_count; i++){
        if(ready[i] == task) return;
    }
    if(ready_count < MAX_TASKS + 1){
        task->state = TASK_READY;
        ready[ready_count++] = task;
    }
}

static void remove_from_ready(os_task_t *task){
    for(int i = 0; i < ready_count; i++){
        if(ready[i] == task){
            ready[i] = ready[--ready_count];
            return;
        }
    }
}

static os_task_t *pick_next(void){
    os_task_t *best = NULL;
    int32_t best_score = -1;
    for(int i = 0; i < ready_count; i++){
        os_task_t *task = ready[i];
        int32_t score = task->priority + (int32_t)task->wait_ticks;
        if(score > best_score){
            best_score = score;
            best = task;
        }
        if(task->wait_ticks < 255) task->wait_ticks++;
    }
    if(best != NULL){
        best->wait_ticks = 0;
        remove_from_ready(best);
    }
    return best;
}

void os_init(void){
    memset(tasks, 0, sizeof(tasks));
    memset(ready, 0, sizeof(ready));
    ready_count = 0;
    current = -1;
    ntasks = 0;
    main_saved = 0;
}

int os_task_create(task_fn_t fn, void *arg, uint8_t *stack, uint32_t stack_size, int priority){
    if(fn == NULL || stack == NULL || stack_size < 128 || ntasks >= MAX_TASKS) return -1;

    os_task_t *task = &tasks[ntasks];
    memset(task, 0, sizeof(*task));
    task->stack = stack;
    task->stack_size = stack_size;
    task->fn = fn;
    task->arg = arg;
    task->priority = priority;
    task->state = TASK_READY;

    uintptr_t top = ((uintptr_t)stack + stack_size) & ~(uintptr_t)0x0F;
    task->ctx.a[1] = (uint32_t)(top - 16);
    task->ctx.sp = task->ctx.a[1];
    task->ctx.a[2] = (uint32_t)task;
    task->ctx.a[0] = (uint32_t)os_task_exit;
    task->ctx.pc = (uint32_t)task_trampoline;
    asm volatile("rsr.ps %0" : "=a"(task->ctx.ps));

    add_to_ready(task);
    return ntasks++;
}

static void task_trampoline(void *arg){
    os_task_t *task = (os_task_t *)arg;
    task->fn(task->arg);
    os_task_exit();
}

static void os_task_exit(void){
    if(current >= 0){
        tasks[current].state = TASK_FINISHED;
        uint32_t state = ets_intr_lock();
        timer1_update_us(1);
        ets_intr_unlock(state);
    }
    for(;;){}
}

void os_yield(void){
    if(current < 0) return;
    os_task_t *task = &tasks[current];
    uint32_t state = ets_intr_lock();
    add_to_ready(task);
    timer1_update_us(1);
    ets_intr_unlock(state);
    while(task->state != TASK_RUNNING){}
}

void os_sleep_ms(uint32_t ms){
    if(current < 0) return;
    os_task_t *task = &tasks[current];
    uint32_t state = ets_intr_lock();
    task->state = TASK_SLEEPING;
    task->wake_ms = hal_millis() + ms;
    timer1_update_us(1);
    ets_intr_unlock(state);
    while(task->state != TASK_RUNNING){}
}

void os_schedule(XtensaContext *ctx){
    uint32_t now = hal_millis();

    for(int i = 0; i < ntasks; i++){
        if(tasks[i].state == TASK_SLEEPING && (int32_t)(now - tasks[i].wake_ms) >= 0){
            add_to_ready(&tasks[i]);
        }
    }

    if(!main_saved){
        os_task_t *main_task = &tasks[MAX_TASKS];
        memset(main_task, 0, sizeof(*main_task));
        main_task->ctx = *ctx;
        main_task->priority = 0;
        main_task->state = TASK_READY;
        main_saved = 1;
        current = MAX_TASKS;
        add_to_ready(main_task);
    }

    if(current >= 0){
        os_task_t *task = &tasks[current];
        if(task->state == TASK_RUNNING) add_to_ready(task);
        task->ctx = *ctx;
    }

    if(ready_count == 0) return;
    os_task_t *next = pick_next();
    if(next == NULL) return;
    if(current >= 0 && next == &tasks[current] && next->state == TASK_RUNNING) return;

    next->ctx.excframe = ctx->excframe;
    next->state = TASK_RUNNING;
    current = (int)(next - tasks);
    xtensa_restore_context_isr(&next->ctx);
}

void timer1_isr_coroutine(XtensaContext *ctx){
    timer1_update_us(1000);
    os_schedule(ctx);
}

void os_start(void){
    if(ntasks == 0) return;
    timer1_start_us(1000);
    for(;;){
        system_soft_wdt_feed();
    }
}
