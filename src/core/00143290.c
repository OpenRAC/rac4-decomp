/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"

/* Converts one decoded picture to the output format: feeds the IPU through DMA channel 4, in two parts when the picture is
 * larger than one transfer, and tells the stream's callbacks before and after. */
void func_00143290();
extern s32 func_00127738(s32);
extern s32 func_001276D0(s32);
extern s32 func_001268D0(s32, s32);
extern s32 func_0012D420(void);
extern s32 func_00142290(s32, s32 *);
int func_0012D420(void);
int func_0012D470(void);
extern void func_00126E20(s32);
extern s32 func_001268C0();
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
    restoreInterrupts = func_0012D420();
    *(volatile u32 *)0x1000B010 = destination & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = quadwords;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (restoreInterrupts) {
        func_0012D470();
    }
    cmd_136D50(ctx, macroblocks | 0x70000000);
    event[0] = 4;
    func_00142290(ctx->handle, event);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* mpeg_convert_picture: Feed src to the IPU and convert to the output on ctx. Use a DMA
 * interrupt for input over 65535 quadwords and split large output commands. */
void func_00143290(MpegConversion *ctx, MpegSource *src)
{
    extern void func_00126E20(s32);
    extern s32 func_001268C0();
    extern s32 func_00127738(s32);
    extern s32 func_001276D0(s32);
    extern s32 func_001268D0(s32, s32);
    extern void func_001430D0();
    extern void D_001438B0();
    MpegDmaEvent event;
    IpuInputTransfer transfer;
    s32 macroblocks;
    s32 small;
    s32 handler;
    s32 restoreInterrupts;
    u32 mask;
    u32 maxQuadwords;

    event.type = 2;
    macroblocks = src->columns * src->rows;
    func_00142290(ctx->handle, (s32 *)&event);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    small = macroblocks < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->needBits = 1;
    ctx->commandClass = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    func_00126E20(0);
    mask = 0xFFFFFFF;
    transfer.addr = src->addr & mask;
    transfer.size = macroblocks * 0x18;
    maxQuadwords = 0xFFFF;
    if (maxQuadwords < transfer.size) {
        handler = func_001268C0(4, D_001438B0, 0, &transfer);
        *(volatile u32 *)0x1000E010 = 0x10;
        func_00127738(4);
        restoreInterrupts = func_0012D420();
        *(volatile u32 *)0x1000B410 = transfer.addr;
        *(volatile u32 *)0x1000B420 = maxQuadwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            func_0012D470();
        }
        transfer.addr = (transfer.addr + 0xFFFF0) & mask;
        transfer.size = transfer.size - maxQuadwords;
        if (small) {
            csc_136D50(ctx, ctx->output, macroblocks);
        } else {
            func_001430D0(ctx, ctx->output, macroblocks);
        }
        func_001276D0(4);
        func_001268D0(4, handler);
    } else {
        restoreInterrupts = func_0012D420();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = transfer.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (restoreInterrupts) {
            func_0012D470();
        }
        transfer.size = 0;
        if (small) {
            csc_136D50(ctx, ctx->output, macroblocks);
        } else {
            func_001430D0(ctx, ctx->output, macroblocks);
        }
    }
    event.type = 3;
    func_00142290(ctx->handle, (s32 *)&event);
}
