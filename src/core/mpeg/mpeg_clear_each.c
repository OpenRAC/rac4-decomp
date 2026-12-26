/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern void enable_interrupts(void);
typedef struct {
    u8 pad0[0x1C0];
    s32 reset_dc;
    u8 pad1C4[0x828 - 0x1C4];
    s32 refill_needed;
} MpegDecoder;

/* Stops the video decoder and its two DMA channels and resets them. */
void mpeg_clear_each(MpegDecoder *dec)
{
    extern void mpeg_ipu_sync();
    s32 interrupts_were_on;

    dec->refill_needed = 1;
    dec->reset_dc = 0;
    interrupts_were_on = disable_interrupts();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        enable_interrupts();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    mpeg_ipu_sync(0, 0);
}
