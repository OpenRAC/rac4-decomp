/* Not matching yet: BYTES 160/1240 (tools/try_func.py func_00143290 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern void func_00142290();

/* localdecomp:start func_00136D50 */
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} MpegDmaEvent;
typedef struct {
    u32 size;
    u32 addr;
} IpuInputTransfer;
typedef struct {
    u32 addr;
    u8 pad4[0xC - 4];
    s32 w;
    s32 h;
} MpegSource;
typedef struct {
    u8 padEC[0xEC];
    u32 fEC;
    u8 padF0[0x828 - 0xF0];
    s32 f828;
    u32 f82C;
    u8 pad830[0x868 - 0x830];
    s32 f868;
} MpegConversion;

/* Writes a command to the IPU and records its command code, noting for codes 2, 3 and 4 that the
   flag at f828 is 0 and otherwise 1. */
static inline void cmd_136D50(MpegConversion *ctx, u32 command)
{
    u32 command_code;

    *(volatile u32 *)0x10002000 = command;
    command_code = command & 0xF0000000;
    ctx->f82C = command_code;
    if (command_code == 0x20000000 || command_code == 0x30000000 || command_code == 0x40000000) {
        ctx->f828 = 0;
    } else {
        ctx->f828 = 1;
    }
}
/* Color-converts fewer than 1024 macroblocks in one run: starts the output DMA, issues the IPU
   conversion command and waits for both to finish, running callback 4 meanwhile. */
static inline void csc_136D50(MpegConversion *ctx, u32 out_addr, s32 mb_count)
{
    s32 interrupts_were_on;
    s32 callback_data[8];
    u32 qword_count = (u32)mb_count << 6;

    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    interrupts_were_on = func_0012D420();
    *(volatile u32 *)0x1000B010 = out_addr & 0xFFFFFFF;
    *(volatile u32 *)0x1000B020 = qword_count;
    *(volatile u32 *)0x1000B000 = 0x100;
    if (interrupts_were_on) {
        func_0012D470();
    }
    cmd_136D50(ctx, mb_count | 0x70000000);
    callback_data[0] = 4;
    func_00142290(ctx->f868, callback_data);
    while ((*(volatile u32 *)0x1000B000 >> 8) & 1) {
    }
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
}

/* Converts a whole decoded picture to RGB with the IPU. Resets the IPU command state, feeds the
   macroblocks in by DMA (with an interrupt handler when they need more than one transfer) and
   runs callbacks 2 and 3 before and after. */
void func_00143290(MpegConversion *ctx, MpegSource *src)
{
    extern void func_00126E20(s32);
    extern s32 func_001268C0();
    extern s32 func_00127738(s32);
    extern s32 func_001276D0(s32);
    extern s32 func_001268D0(s32, s32);
    extern void func_001430D0();
    extern void func_001438B0();
    MpegDmaEvent callback_data;
    IpuInputTransfer input_dma;
    s32 mb_count;
    s32 single_run;
    s32 handler_id;
    s32 interrupts_were_on;
    u32 mask;
    u32 max_qwords;

    callback_data.type = 2;
    mb_count = src->w * src->h;
    func_00142290(ctx->f868, (s32 *)&callback_data);
    if (*(volatile u32 *)0x10002010 & 0x4000) {
        *(volatile u32 *)0x10002010 = 0x40000000;
    }
    single_run = mb_count < 0x400;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    *(volatile u32 *)0x10002000 = 0;
    ctx->f828 = 1;
    ctx->f82C = 0;
    while ((s32)*(volatile u32 *)0x10002010 < 0) {
    }
    func_00126E20(0);
    mask = 0xFFFFFFF;
    input_dma.addr = src->addr & mask;
    input_dma.size = mb_count * 0x18;
    max_qwords = 0xFFFF;
    if (max_qwords < input_dma.size) {
        handler_id = func_001268C0(4, func_001438B0, 0, &input_dma);
        *(volatile u32 *)0x1000E010 = 0x10;
        func_00127738(4);
        interrupts_were_on = func_0012D420();
        *(volatile u32 *)0x1000B410 = input_dma.addr;
        *(volatile u32 *)0x1000B420 = max_qwords;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            func_0012D470();
        }
        input_dma.addr = (input_dma.addr + 0xFFFF0) & mask;
        input_dma.size = input_dma.size - max_qwords;
        if (single_run) {
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            func_001430D0(ctx, ctx->fEC, mb_count);
        }
        func_001276D0(4);
        func_001268D0(4, handler_id);
    } else {
        interrupts_were_on = func_0012D420();
        *(volatile u32 *)0x1000B410 = src->addr & mask;
        *(volatile u32 *)0x1000B420 = input_dma.size;
        *(volatile u32 *)0x1000B400 = 0x101;
        if (interrupts_were_on) {
            func_0012D470();
        }
        input_dma.size = 0;
        if (single_run) {
            csc_136D50(ctx, ctx->fEC, mb_count);
        } else {
            func_001430D0(ctx, ctx->fEC, mb_count);
        }
    }
    callback_data.type = 3;
    func_00142290(ctx->f868, (s32 *)&callback_data);
}
