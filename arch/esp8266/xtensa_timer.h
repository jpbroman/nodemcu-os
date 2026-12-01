#ifndef XTENSA_TIMER_H
#define XTENSA_TIMER_H

#include <stdint.h>
#include "xtensa_context.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FRC1_INT_TYPE_EDGE   (0U << 0)
#define FRC1_INT_TYPE_LEVEL  (1U << 0)
#define FRC1_PRESCALE_DIV1   (0U << 2)
#define FRC1_PRESCALE_DIV16  (1U << 2)
#define FRC1_PRESCALE_DIV256 (2U << 2)
#define FRC1_AUTO_LOAD       (1U << 6)
#define FRC1_ENABLE          (1U << 7)
#define FRC1_INT_STATUS      (1U << 8)

void timer1_start_us(uint32_t period_us);
void timer1_update_us(uint32_t period_us);
void timer1_clear(void);

void timer1_isr_coroutine(XtensaContext *ctx);

#ifdef __cplusplus
}
#endif

#endif
