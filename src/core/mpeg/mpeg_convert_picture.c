/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Converts one decoded picture to the output format: feeds the IPU through DMA channel 4, in two parts when the picture is
 * larger than one transfer, and tells the stream's callbacks before and after. */
void mpeg_convert_picture();
extern s32 enable_dmac_safe(s32);
extern s32 disable_dmac_safe(s32);
extern s32 remove_dmac_handler(s32, s32);
extern s32 disable_interrupts(void);
extern s32 mpeg_dispatch_callback(s32, s32 *);
int disable_interrupts(void);
int enable_interrupts(void);
extern void flush_cache(s32);
extern s32 add_dmac_handler_arg();
typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} MpegDmaEvent;
typedef struct {
    u32 size;
    u32 addr;
} IpuInputTransfer;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 columns;
    s32 rows;
} MpegSource;
typedef struct {
    u8 padEC[0xEC];
    u32 output;
    u8 padF0[0x828 - 0xF0];
    s32 needBits;
    u32 commandClass;
    u8 pad830[0x868 - 0x830];
    s32 handle;
} MpegConversion;
static inline void cmd_136D50(MpegConversion *ctx, u32 command)
{
    u32 type;

    *(volatile u32 *)0x10002000 = command;
    type = command & 0xF0000000;
    ctx->commandClass = type;
    if (type == 0x20000000 || type == 0x30000000 || type == 0x40000000) {
        ctx->needBits = 0;
    } else {
        ctx->needBits = 1;
    }
}
static inline void csc_136D50(MpegConversion *ctx, u32 destination, s32 macroblocks)
{
    s32 restoreInterrupts;
    s32 event[8];
    u32 quadwords = (u32)macroblocks << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    restoreInterrupts = disable_interrupts();
    *(volatile u32 *)0x1000B010 = destination & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = quadwords;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (restoreInterrupts) {
        enable_interrupts();
    }
    cmd_136D50(ctx, macroblocks | 0x70000000);
    event[0] = 4;
    mpeg_dispatch_callback(ctx->handle, event);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* Converts a decoded picture to the output format: feeds it to the IPU by DMA (with an interrupt
   handler for transfers above 65535 quadwords) and runs color conversion, calling the stream
   callbacks before and after. */
void mpeg_convert_picture(MpegConversion *decoder, MpegSource *picture)
{
    extern void flush_cache(s32);
    extern s32 add_dmac_handler_arg();
    extern s32 enable_dmac_safe(s32);
    extern s32 disable_dmac_safe(s32);
    extern s32 remove_dmac_handler(s32, s32);
    extern void mpeg_convert_large_picture();
    extern void mpeg_convert_picture_interrupt();
    MpegDmaEvent event;
    IpuInputTransfer transfer;
    s32 macroblocks;
    s32 small;
    s32 handler;
    s32 restoreInterrupts;
    u32 mask;
    u32 maxQuadwords;

    event.type = 2;
    macroblocks = picture->columns * picture->rows;
    mpeg_dispatch_callback(decoder->handle, (s32 *)&event);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    small = macroblocks < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    decoder->needBits = 1;
    decoder->commandClass = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    flush_cache(0);
    mask = 0xFFFFFFF;
    transfer.addr = picture->addr & mask;
    transfer.size = macroblocks * 0x18;
    maxQuadwords = 0xFFFF;
    if (maxQuadwords < transfer.size) {
        handler = add_dmac_handler_arg(4, mpeg_convert_picture_interrupt, 0, &transfer);
        *(volatile u32 *)0x1000E010 = 0x10;
        enable_dmac_safe(4);
        restoreInterrupts = disable_interrupts();
        *(volatile u32 *)0x1000B410 = transfer.addr;
        *(volatile u32 *)0x1000B420 = maxQuadwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            enable_interrupts();
        }
        transfer.addr = (transfer.addr + 0xFFFF0) & mask;
        transfer.size = transfer.size - maxQuadwords;
        if (small) {
            csc_136D50(decoder, decoder->output, macroblocks);
        } else {
            mpeg_convert_large_picture(decoder, decoder->output, macroblocks);
        }
        disable_dmac_safe(4);
        remove_dmac_handler(4, handler);
    } else {
        restoreInterrupts = disable_interrupts();
        *(volatile u32 *)0x1000B410 = picture->addr & mask;
        *(volatile u32 *)0x1000B420 = transfer.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            enable_interrupts();
        }
        transfer.size = 0;
        if (small) {
            csc_136D50(decoder, decoder->output, macroblocks);
        } else {
            mpeg_convert_large_picture(decoder, decoder->output, macroblocks);
        }
    }
    event.type = 3;
    mpeg_dispatch_callback(decoder->handle, (s32 *)&event);
}
