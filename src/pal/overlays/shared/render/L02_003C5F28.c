#include "common.h"

typedef struct Type1 {
    s32 f0;
    u8 pad4[0x24 - 0x4];
    f32 f24;
    u8 pad28[0x33 - 0x28];
    u8 f33;
    u8 pad34[0x37 - 0x34];
    u8 f37;
    u8 pad38;
    u8 f39;
    u8 f3A;
    u8 f3B;
    u8 f3C;
    u8 pad3D[0x60 - 0x3D];
    f32 f60;
    s8 f64;
    s8 f65;
    s8 f66;
    s8 f67;
    s8 f68;
    s8 f69;
    u8 f6A;
} Type1;

typedef struct Type2 {
    u8 pad0[0xA0];
    f32 fA0;
    u8 padA4[0xB0 - 0xA4];
    f32 fB0;
    u8 padB4[0x210 - 0xB4];
    f32 f210;
} Type2;

extern u64 func_004495D8(s32, s32);
extern f32 func_L02_00511F70(f32);
extern u64 D_0038CFB0[];
extern s32 D_0022367C;
extern s32 D_00223680;
extern s32 D_00223684;
extern s32 D_00223688;
extern Type2 D_0023CAC0;

/* Builds the GS packet (tag, then data/address pairs) for a texture and its mipmap levels in D_0038CFB0. */
void func_L02_003C5F28(Type1 *p)
{
    s32 i;
    s32 size;
    u64 tex;
    u64 w;
    s32 lod;
    s32 n;
    s32 mag;

    D_0038CFB0[0] = 0x1000000000008000;
    D_0038CFB0[1] = 0xE;
    i = 2;
    D_0038CFB0[i++] = ((u64)p->f33 << 32) | (p->f39 ? 0x68 : 0x64);
    D_0038CFB0[i++] = 0x42;
    D_0038CFB0[i++] = ((u64)p->f37 << 32) | 0x64;
    D_0038CFB0[i++] = 0x43;
    D_0038CFB0[i++] = 0x50000;
    D_0038CFB0[i++] = 0x47;
    D_0038CFB0[i++] = 0x51001;
    D_0038CFB0[i++] = 0x48;
    D_0038CFB0[i++] = 0;
    D_0038CFB0[i++] = 8;
    D_0038CFB0[i++] = 0;
    D_0038CFB0[i++] = 9;
    D_0038CFB0[i++] = 0x60;
    D_0038CFB0[i++] = 0x15;
    D_0038CFB0[i++] = p->f3A | ((u64)p->f3B << 8) | ((u64)p->f3C << 16);
    D_0038CFB0[i++] = 0x3D;
    D_00223680 = 0;
    D_00223684 = 0;
    D_00223688 = 0;
    size = 0;
    if (p->f0 >= 0) {
        tex = func_004495D8(p->f0 + 0x62, 1);
        size = 1 << (s32)((tex >> 26) & 0xF);
        w = (tex >> 14) & 0x3F;
        if (p->f64 >= 0) {
            w = (w + 1) >> 1;
            D_00223680 = 1;
            D_00223684 |= (s32)w << 14;
            if (p->f65 >= 0) {
                w = (w + 1) >> 1;
                D_00223680 = 2;
                if (p->f66 >= 0) {
                    w = (w + 1) >> 1;
                    D_00223680 = 3;
                    if (p->f67 >= 0) {
                        w = (w + 1) >> 1;
                        D_00223680 = 4;
                        D_00223688 |= (s32)w << 14;
                        if (p->f68 >= 0) {
                            D_00223680 = 5;
                            if (p->f69 >= 0) {
                                D_00223680 = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (D_00223680 > 0) {
        lod = (s32)((p->f60 - func_L02_00511F70(p->f24 * D_0023CAC0.f210 * 1024.0f
                                                 / ((f32)size * D_0023CAC0.fB0 * D_0023CAC0.fA0))) * 16.0f);
        mag = 4;
        if (p->f6A) {
            mag = 5;
        }
        D_0038CFB0[i++] = ((u64)D_00223680 << 2) | 0x20 | ((u64)mag << 6) | ((u64)lod << 32);
        D_0038CFB0[i++] = 0x14;
    } else {
        D_0038CFB0[i++] = 0x60;
        D_0038CFB0[i++] = 0x14;
    }
    n = i >> 1;
    D_0038CFB0[0] |= n - 1;
    D_0022367C = n;
}
