#ifndef PAL_TEXTURE_BANK_H
#define PAL_TEXTURE_BANK_H

#include "common.h"
#include "vu0.h"

typedef struct TexImage {
    s32 pad0[2];
    s32 width;
    s32 height;
    s32 pad10[4];
    u8 clut[0x400];
    u8 pixels[1];
} TexImage;

typedef struct Ent {
    s32 off;
    s32 size;
    s32 headOff;
    s32 headSize;
} Ent;

typedef struct Table {
    u8 pad0[0x9AC];
    s32 x9AC;
    Ent list[20];
} Table;

typedef struct Regs {
    u64 tex0;
    u64 a;
    u64 b;
} Regs;

extern u8 D_001DFCE0[];
extern s32 D_001DFD70[];
extern Table D_001C20C0;
extern void func_004E8758(s32 mask);
extern s32 func_0048A6E0(s32 a0);
extern void func_00163550(s32 repeat);
extern u32 func_001638B0(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern void func_00126E20(s32);
extern int func_00139130(u64 *p1, u64 *p2);
extern void func_00131A08(s32, s32);
extern void func_004636C0(void *, s32, u8 *, s32);

#define PAL_TEXTURE_INDEX_INITIALIZER { 0, 1, 2, 3, 4, 5, 6, 7 }

#endif
