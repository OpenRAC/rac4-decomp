/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001360D0 (NTSC-U func_001360D0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0xEC];
    u32 fEC;
    u8 padF0[4];
    int fF4;
    int fF8;
    u8 padFC[0x184 - 0xFC];
    int f184;
} MpegDecoder;
typedef struct {
    u32 f0;
    u8 pad4[0xC - 4];
    int fC;
    int f10;
} Picture;
int disable_interrupts(void);
int enable_interrupts(void);

/* Copies a decoded picture to the output buffer through the scratchpad DMA channels, one
   macroblock column at a time, in two passes for field output. */
void func_00142610(MpegDecoder *decoder, Picture *picture)
{
    u32 src;
    u32 dst;
    int column_bytes;
    int quadwords;
    int var1;
    int cnt;
    u32 var2;
    int i;
    int j;
    int di;
    u32 a;
    u32 b;

    src = picture->f0 & 0x0FFFFFFF;
    var2 = decoder->fEC & 0x0FFFFFFF;
    if (decoder->f184 == 3 || decoder->fF4 == 0) {
        column_bytes = picture->f10 * 0x180;
        quadwords = column_bytes >> 4;
        if (decoder->fF4) {
            var1 = (decoder->fF4 >> 4) * 0x180;
        } else {
            var1 = column_bytes;
        }
        cnt = 1;
    } else {
        var1 = (decoder->fF4 >> 4) * 0xC0;
        column_bytes = (picture->f10 >> 1) * 0x180;
        quadwords = column_bytes >> 4;
        cnt = 2;
    }
    for (i = 0; i < cnt; i++) {
        dst = var2;
        for (j = 0; j < picture->fC; j++) {
            di = disable_interrupts();
            *(volatile u32 *)0x1000D480 = 0;
            *(volatile u32 *)0x1000D410 = src;
            *(volatile u32 *)0x1000D420 = quadwords;
            *(volatile u32 *)0x1000D400 = 0x101;
            if (di) {
                enable_interrupts();
            }
            a = src + column_bytes;
            b = dst + var1;
            while (*(volatile u32 *)0x1000D400 & 0x100) {
            }
            di = disable_interrupts();
            *(volatile u32 *)0x1000D080 = 0;
            *(volatile u32 *)0x1000D010 = dst;
            *(volatile u32 *)0x1000D020 = quadwords;
            *(volatile u32 *)0x1000D000 = 0x100;
            if (di) {
                enable_interrupts();
            }
            while (*(volatile u32 *)0x1000D000 & 0x100) {
            }
            while (*(volatile u32 *)0x1000D020) {
            }
            dst = b;
            src = a;
        }
        var2 += decoder->fF8 * 0xC0;
    }
}
