/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 enable_dmac_safe(s32);
extern s32 disable_dmac_safe(s32);
extern s32 remove_dmac_handler(s32, s32);
extern s32 disable_interrupts(void);
extern s32 mpeg_error();
extern s32 mpeg_dispatch_callback(s32, s32 *);
int disable_interrupts(void);
int enable_interrupts(void);
typedef struct IpuOutputTransfer {
    volatile s32 done; /* volatile: the IPU output interrupt handler, `mpeg_convert_dma_handler` */
    s32 err;
    s32 size;
    s32 addr;
    s32 chunks;
} IpuOutputTransfer;
typedef struct MpegHandle {
    u8 pad0[0x868];
    void *handle;
} MpegHandle;
extern s32 add_dmac_handler_arg();
extern void mpeg_convert_dma_handler();
extern char str_csc_handler_error[];

/* mpeg_convert_large_picture: Convert macroblocks to destination in chunks of up to 1023. Wait
 * for channel 3 interrupts to finish the output and report errors to decoder. */
void mpeg_convert_large_picture(MpegHandle *decoder, u32 destination, s32 macroblocks)
{
    s32 event[8];
    IpuOutputTransfer transfer;
    s32 handler;
    s32 restoreInterrupts;

    transfer.chunks = macroblocks / 0x3FF + 1;
    transfer.size = macroblocks;
    transfer.addr = (destination + 0xFFC00) & 0xFFFFFFF;
    transfer.err = 0;
    transfer.done = 0;
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    handler = add_dmac_handler_arg(3, mpeg_convert_dma_handler, 0, &transfer);
    *(volatile u32 *)0x1000E010 = 8;
    enable_dmac_safe(3);
    restoreInterrupts = disable_interrupts();
    {
        volatile u32 *madr = (volatile u32 *)0x1000B010; /* volatile: the IPU output interrupt handler, `mpeg_convert_dma_handler` */
        volatile u32 *qwc = (volatile u32 *)0x1000B020; /* volatile: the IPU output interrupt handler, `mpeg_convert_dma_handler` */
        volatile u32 *chcr = (volatile u32 *)0x1000B000; /* volatile: the IPU output interrupt handler, `mpeg_convert_dma_handler` */
        *madr = destination & 0xFFFFFFF;
        *qwc = 0xFFC0;
        *chcr = 0x100;
    }
    if (restoreInterrupts) {
        enable_interrupts();
    }
    *(volatile u32 *)0x10002000 = 0x700003FF;
    event[0] = 4;
    mpeg_dispatch_callback((s32)decoder->handle, event);
    while (transfer.done < transfer.chunks) {
    }
    if (transfer.err) {
        mpeg_error(decoder, str_csc_handler_error);
    }
    while (*(volatile s32 *)0x10002010 < 0) {
    }
    disable_dmac_safe(3);
    remove_dmac_handler(3, handler);
}
