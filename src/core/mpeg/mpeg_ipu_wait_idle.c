/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001325A0 (NTSC-U func_001325A0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x82C];
    int last_command;
    u8 pad830[0x868 - 0x830];
    int f868;
    u8 pad86C[0x878 - 0x86C];
    int aborted;
} MpegDecoder;
int mpeg_request_input(int x);
void mpeg_abort_ipu_dma(void);

/* Waits until the IPU is no longer busy, asking the stream for more data when the input FIFO
   runs low, and aborts if none arrives. */
void mpeg_ipu_wait_idle(MpegDecoder *decoder)
{
    int spins;
    u32 bp;
    int var1;
    u32 var2;

    spins = 0;
    while ((*(volatile u32 *)0x10002010 & 0x80004000) == 0x80000000) {
        bp = *(volatile u32 *)0x10002020;
        var1 = decoder->last_command;
        var2 = ((bp & 0xFF00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7F);
        if ((var1 == 0x20000000 || var1 == 0x30000000 || var1 == 0x40000000) && var2 < 0x20 &&
            *(volatile u32 *)0x1000B420 == 0) {
            mpeg_request_input(decoder->f868);
            if (decoder->aborted) {
                goto err;
            }
            spins = 0;
        }
        if (spins++ > 0x1388) {
            mpeg_request_input(decoder->f868);
            if (decoder->aborted) {
            err:
                mpeg_abort_ipu_dma();
                decoder->last_command = 0;
                return;
            }
            spins = 0;
        }
    }
    decoder->last_command = 0;
}
