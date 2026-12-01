#ifndef XTENSA_CONTEXT_H
#define XTENSA_CONTEXT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Layouten används direkt av assembly-koden. Ändra inte ordningen. */
typedef struct {
    uint32_t a[16];
    uint32_t ps;
    uint32_t pc;
    uint32_t sp;
    uint32_t sar;
    uint32_t excframe;
    uint32_t scratch[16];
} XtensaContext;

void xtensa_save_context(XtensaContext *ctx);
void xtensa_restore_context(const XtensaContext *ctx);
void xtensa_restore_context_isr(const XtensaContext *ctx);

#ifdef __cplusplus
}
#endif

#endif
