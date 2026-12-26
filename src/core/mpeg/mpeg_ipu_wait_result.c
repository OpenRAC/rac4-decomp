/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00132708 (NTSC-U func_00132708, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x82C];
    s32 last_command;
    u8 pad830[0x868 - 0x830];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 aborted;
} MpegDecoder;

extern s32 mpeg_request_input(s32);
extern void mpeg_abort_ipu_dma(void);

/* Waits for the IPU command result, refilling input through the no-data callback when it runs
   low. Returns the 64-bit result register. */
long mpeg_ipu_wait_result(MpegDecoder *decoder)
{
    long result;
    s32 spins;
    u32 bp;
    s32 m;
    u32 var1;

    spins = 0;
    while ((result = *(volatile long *)0x10002000) < 0 && !(*(volatile u32 *)0x10002010 & 0x4000)) {
        bp = *(volatile u32 *)0x10002020;
        m = decoder->last_command;
        var1 = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if ((m == 0x20000000 || m == 0x30000000 || m == 0x40000000) && var1 < 0x20
            && *(volatile u32 *)0x1000B420 == 0) {
            mpeg_request_input(decoder->f868);
            if (decoder->aborted != 0) {
                mpeg_abort_ipu_dma();
                break;
            }
            spins = 0;
        }
        if (spins++ >= 0x1F5) {
            mpeg_request_input(decoder->f868);
            if (decoder->aborted != 0) {
                mpeg_abort_ipu_dma();
                break;
            }
            spins = 0;
        }
    }
    decoder->last_command = 0;
    return result;
}
