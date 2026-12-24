/* cflags: -G0 */
#include "common.h"

typedef struct { u32 f0; u32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; u32 f20; u32 f24; u32 f28; u32 f2C; u32 f30; u32 f34; u32 f38; u32 f3C; s32 f40; s32 f44; } Type1;

extern s32 func_00126BE0(s32);
extern s32 func_00126BC0(s32);
extern void func_004F0C58(s32);
extern void func_004F0BE8(s32);
extern s32 func_004F0BA0();

/* Resume the saved DMA: back the input address up over the data the IPU had buffered but not
   decoded, then restore both channels and the IPU bit position. Returns 1. */
s32 func_004F1308(Type1 *vi_buf) {
    u32 saved_bp = vi_buf->f38;
    u32 bit_position = saved_bp & 0x7F;
    u32 buffered_qwords = ((saved_bp >> 16) & 3) + ((saved_bp >> 8) & 0xF);
    u32 madr = vi_buf->f1C - buffered_qwords * 16;
    u32 qwc = vi_buf->f24 + buffered_qwords;
    u32 chcr = vi_buf->f28 | 0x100;
    u32 tadr = vi_buf->f20;
    func_00126BE0(vi_buf->f40);
    if (madr < vi_buf->f0) {
        s32 tag;
        s32 m;
        qwc = (vi_buf->f0 - madr) >> 4;
        tadr = vi_buf->f4 & 0xFFFFFFF;
        madr += vi_buf->f8 << 11;
        tag = 0;
        if (vi_buf->f1C != vi_buf->f0) {
            tag = vi_buf->f1C == vi_buf->f0 + (vi_buf->f8 << 11) ? 0 : 3;
        }
        chcr = (vi_buf->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
        m = (vi_buf->f8 - vi_buf->fC) % vi_buf->f8;
        if (m < 0 || m >= vi_buf->f10) {
            vi_buf->fC = vi_buf->f8 - 1;
            vi_buf->f10 = vi_buf->f10 + 1;
        }
    } else {
        s32 a = func_004F0BA0(vi_buf, vi_buf->f1C);
        s32 b = func_004F0BA0(vi_buf, madr);
        if (a != b) {
            s32 tag;
            s32 m;
            tadr = (vi_buf->f4 + a * 16) & 0xFFFFFFF;
            qwc = (vi_buf->f0 + (a << 11) - madr) >> 4;
            tag = vi_buf->f0 + (vi_buf->f1C - vi_buf->f0) % (u32)(vi_buf->f8 << 11) == vi_buf->f0 + (((vi_buf->fC + vi_buf->f10) % vi_buf->f8) << 11) ? 0 : 3;
            chcr = (vi_buf->f28 & 0xFFFFFFF) | (tag << 28) | 0x100;
            m = (b + vi_buf->f8 - vi_buf->fC) % vi_buf->f8;
            if (m < 0 || m >= vi_buf->f10) {
                vi_buf->fC = b;
                vi_buf->f10 = vi_buf->f10 + 1;
            }
        }
    }
    if (vi_buf->f2C != 0 && vi_buf->f30 != 0) {
        *(volatile u32 *)0x1000B010 = vi_buf->f2C;
        *(volatile u32 *)0x1000B020 = vi_buf->f30;
        func_004F0BE8(vi_buf->f34 | 0x100);
    }
    if (vi_buf->f10 != 0) {
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
        *(volatile u32 *)0x10002000 = bit_position;
        if (*(volatile s32 *)0x10002010 < 0) { do {} while (*(volatile s32 *)0x10002010 < 0); }
    }
    *(volatile u32 *)0x1000B410 = madr;
    *(volatile u32 *)0x1000B430 = tadr;
    *(volatile u32 *)0x1000B420 = qwc;
    if (vi_buf->f10 != 0) {
        func_004F0C58(chcr);
    }
    *(volatile u32 *)0x10002010 = vi_buf->f3C;
    vi_buf->f44 = 1;
    func_00126BC0(vi_buf->f40);
    return 1;
}
