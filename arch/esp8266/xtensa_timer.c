#include "xtensa_timer.h"
#include <c_types.h>
#include <osapi.h>
#include <ets_sys.h>
#include <eagle_soc.h>
#include <user_interface.h>

#ifndef ICACHE_RAM_ATTR
#define ICACHE_RAM_ATTR
#endif

#define US_TO_RTC_TIMER_TICKS(t) \
    ((t) ? (((t) > 0x35A) ? \
        (((t) >> 2) * ((APB_CLK_FREQ >> 4) / 250000) + ((t) & 0x3) * ((APB_CLK_FREQ >> 4) / 1000000)) : \
        (((t) * (APB_CLK_FREQ >> 4)) / 1000000)) : 0)

static XtensaContext isr_entry_ctx;

ICACHE_RAM_ATTR __attribute__((naked))
void timer1_isr(void *arg, void *frame){
    (void)arg;
    asm volatile(
        "mov a2, %0\n"
        "s32i a3, a2, 80\n"
        "l32i a4, a3, 0\n"
        "s32i a4, a2, 68\n"
        "l32i a4, a3, 4\n"
        "s32i a4, a2, 64\n"
        "l32i a4, a3, 8\n"
        "s32i a4, a2, 76\n"
        "l32i a4, a3, 16\n"
        "s32i a4, a2, 0\n"
        "l32i a4, a3, 20\n"
        "s32i a4, a2, 8\n"
        "l32i a4, a3, 24\n"
        "s32i a4, a2, 12\n"
        "l32i a4, a3, 28\n"
        "s32i a4, a2, 16\n"
        "l32i a4, a3, 32\n"
        "s32i a4, a2, 20\n"
        "l32i a4, a3, 36\n"
        "s32i a4, a2, 24\n"
        "l32i a4, a3, 40\n"
        "s32i a4, a2, 28\n"
        "l32i a4, a3, 44\n"
        "s32i a4, a2, 32\n"
        "l32i a4, a3, 48\n"
        "s32i a4, a2, 36\n"
        "l32i a4, a3, 52\n"
        "s32i a4, a2, 40\n"
        "l32i a4, a3, 56\n"
        "s32i a4, a2, 44\n"
        "l32i a4, a3, 60\n"
        "s32i a4, a2, 48\n"
        "l32i a4, a3, 64\n"
        "s32i a4, a2, 52\n"
        "l32i a4, a3, 68\n"
        "s32i a4, a2, 56\n"
        "l32i a4, a3, 72\n"
        "s32i a4, a2, 60\n"
        "addi a4, a3, 256\n"
        "s32i a4, a2, 72\n"
        "s32i a4, a2, 4\n"
        :
        : "r"(&isr_entry_ctx), "r"(frame));

    timer1_isr_coroutine(&isr_entry_ctx);
}

ICACHE_RAM_ATTR
void timer1_start_us(uint32_t period_us){
    TIMER_REG_WRITE(FRC1_CTRL_ADDRESS,
        FRC1_ENABLE | FRC1_AUTO_LOAD | FRC1_PRESCALE_DIV16 | FRC1_INT_TYPE_EDGE);
    ETS_FRC_TIMER1_INTR_ATTACH(timer1_isr, NULL);
    TM1_EDGE_INT_ENABLE();
    ETS_FRC1_INTR_ENABLE();
    TIMER_REG_WRITE(FRC1_LOAD_ADDRESS, US_TO_RTC_TIMER_TICKS(period_us));
}

ICACHE_RAM_ATTR
void timer1_update_us(uint32_t period_us){
    TIMER_REG_WRITE(FRC1_LOAD_ADDRESS, US_TO_RTC_TIMER_TICKS(period_us));
    TM1_EDGE_INT_ENABLE();
}

ICACHE_RAM_ATTR
void timer1_clear(void){
    TIMER_REG_WRITE(FRC1_CTRL_ADDRESS, 0);
    TM1_EDGE_INT_DISABLE();
    ETS_FRC1_INTR_DISABLE();
}
