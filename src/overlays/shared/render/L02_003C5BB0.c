/* Ported from func_L02_0030FF48 in OpenRAC rac3-decomp (src/levels/shared/L02_0030FA80.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"

typedef struct Gfx_0030FF48 {
    s32 f00;
    u8 pad04[0x20];
    f32 f24;
    u8 pad28[0xB];
    u8 b33;
    u8 pad34[3];
    u8 b37;
    u8 pad38;
    u8 b39;
    u8 b3A;
    u8 b3B;
    u8 b3C;
    u8 pad3D[0x23];
    f32 f60;
    s8 c64;
    s8 c65;
    s8 c66;
    s8 c67;
    s8 c68;
    s8 c69;
    u8 b6A;
} Gfx_0030FF48;
typedef unsigned long UL_0030FF48;

extern UL_0030FF48 D_0038CFB0[];
extern s32 D_0022357C;
extern s32 D_00223580;
extern s32 D_00223584;
extern s32 D_00223588;
extern f32 D_0023C9C0[];
extern s64 func_L00_005AFBE8(s32, s32);
extern f32 func_L02_0050F9B8(f32);

/* Builds the GS register list for drawing a water surface, including its mipmap settings, and
   records its length. */
void func_L02_003C5BB0(Gfx_0030FF48 *surface) {
    s32 count;
    s32 mask;
    UL_0030FF48 v;
    UL_0030FF48 t;
    f32 r;

    count = 0;
    D_0038CFB0[count++] = 0x1000000000008000UL;
    D_0038CFB0[count++] = 0xE;
    D_0038CFB0[count++] = ((UL_0030FF48)surface->b33 << 32) | (surface->b39 ? 0x68 : 0x64);
    D_0038CFB0[count++] = 0x42;
    D_0038CFB0[count++] = ((UL_0030FF48)surface->b37 << 32) | 0x64;
    D_0038CFB0[count++] = 0x43;
    D_0038CFB0[count++] = 0x50000;
    D_0038CFB0[count++] = 0x47;
    D_0038CFB0[count++] = 0x51001;
    D_0038CFB0[count++] = 0x48;
    D_0038CFB0[count++] = 0;
    D_0038CFB0[count++] = 8;
    D_0038CFB0[count++] = 0;
    D_0038CFB0[count++] = 9;
    D_0038CFB0[count++] = 0x60;
    D_0038CFB0[count++] = 0x15;
    D_0038CFB0[count++] = surface->b3A | ((UL_0030FF48)surface->b3B << 8) | ((UL_0030FF48)surface->b3C << 16);
    D_0038CFB0[count++] = 0x3D;
    D_00223580 = 0;
    D_00223584 = 0;
    D_00223588 = 0;
    mask = 0;
    if (surface->f00 >= 0) {
        v = func_L00_005AFBE8(surface->f00 + 0x62, 1);
        mask = 1 << (s32)((v >> 26) & 0xF);
        t = (v >> 14) & 0x3F;
        if (surface->c64 >= 0) {
            D_00223580 = 1;
            t = (t + 1) >> 1;
            D_00223584 |= (s32)t << 14;
            if (surface->c65 >= 0) {
                D_00223580 = 2;
                t = (t + 1) >> 1;
                if (surface->c66 >= 0) {
                    D_00223580 = 3;
                    t = (t + 1) >> 1;
                    if (surface->c67 >= 0) {
                        t = (t + 1) >> 1;
                        D_00223588 |= (s32)t << 14;
                        D_00223580 = 4;
                        if (surface->c68 >= 0) {
                            D_00223580 = 5;
                            if (surface->c69 >= 0) {
                                D_00223580 = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (D_00223580 > 0) {
        s32 sel;
        UL_0030FF48 w;
        UL_0030FF48 c;
        r = func_L02_0050F9B8(surface->f24 * D_0023C9C0[0x84] * 1024.0f /
                          ((f32)mask * D_0023C9C0[0x2C] * D_0023C9C0[0x28]));
        w = (UL_0030FF48)(s32)((surface->f60 - r) * 16.0f) << 32;
        sel = surface->b6A ? 5 : 4;
        c = ((UL_0030FF48)sel << 6) | 0x20;
        D_0038CFB0[count++] = ((UL_0030FF48)D_00223580 << 2) | c | w;
        D_0038CFB0[count++] = 0x14;
    } else {
        D_0038CFB0[count++] = 0x60;
        D_0038CFB0[count++] = 0x14;
    }
    D_0038CFB0[0] |= (count >> 1) - 1;
    D_0022357C = count >> 1;
}
