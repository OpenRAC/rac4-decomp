/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void sce_ipu_init(void);

/* Pauses the video decoder's two DMA channels and flushes them. */
s32 func_00142090(void) {
    s32 interrupts_were_on = disable_interrupts();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000B400 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        enable_interrupts();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    sce_ipu_init();
    return 1;
}
