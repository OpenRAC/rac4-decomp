/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001360D0 (NTSC-U func_001360D0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0xEC];
    u32 output_buffer;
    u8 padF0[4];
    int output_height;
    int output_max_macroblocks;
    u8 padFC[0x184 - 0xFC];
    int picture_structure;
} MpegDecoder;
typedef struct {
    u32 data;
    u8 pad4[0xC - 4];
    int mb_width;
    int mb_height;
} Picture;
int disable_interrupts(void);
int enable_interrupts(void);

/* Copies a decoded picture to the output buffer through the scratchpad DMA channels, one
   macroblock column at a time, in two passes for field output. */
void mpeg_copy_picture(MpegDecoder *decoder, Picture *picture)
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

    src = picture->data & 0x0FFFFFFF;
    var2 = decoder->output_buffer & 0x0FFFFFFF;
    if (decoder->picture_structure == 3 || decoder->output_height == 0) {
        column_bytes = picture->mb_height * 0x180;
        quadwords = column_bytes >> 4;
        if (decoder->output_height) {
            var1 = (decoder->output_height >> 4) * 0x180;
        } else {
            var1 = column_bytes;
        }
        cnt = 1;
    } else {
        var1 = (decoder->output_height >> 4) * 0xC0;
        column_bytes = (picture->mb_height >> 1) * 0x180;
        quadwords = column_bytes >> 4;
        cnt = 2;
    }
    for (i = 0; i < cnt; i++) {
        dst = var2;
        for (j = 0; j < picture->mb_width; j++) {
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
        var2 += decoder->output_max_macroblocks * 0xC0;
    }
}
