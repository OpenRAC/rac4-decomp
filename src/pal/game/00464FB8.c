#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

typedef struct {
    u8 *f0;
    u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18[12];
    s32 f48;
    s32 f4C;
    s32 f50;
} Type2;

typedef struct {
    u8 *f0;
    u8 f4;
    u8 f5;
    s16 f6;
    u8 *f8;
    u8 fC;
    u8 fD;
    s16 fE;
} Type3;

extern u64 D_002214C0;
extern s32 vram_alloc_ptr;
extern s32 D_00221304;
extern Type3 D_00237A40[];

/* Checks a "PIF2" image header, reserves its texture and palette in GS memory and returns its TEX0 word. */
u64 func_00464FB8(Type1 *h)
{
    Type2 s;
    s32 fmt;
    s32 bad;
    s32 old;
    s32 cbp;
    s32 tbp;
    s32 size;
    s32 tbw;
    s32 n;
    u64 tex0;

    fmt = h->f10 & 0x7F;
    s.f14 = (fmt == 0x14) ? 0x40 : 0x400;
    s.f0 = (u8 *)h + 0x20;
    s.f4C = 30 - plzcw_asm(h->f8);
    s.f50 = 30 - plzcw_asm(h->fC);
    s.f4 = (u8 *)h + 0x20 + s.f14;
    bad = 0;
    if (h->f0 != 0x50494632 || !(fmt >= 0x13 && fmt <= 0x14) || !(s.f4C >= 3 && s.f4C <= 9)
        || !(s.f50 >= 3 && s.f50 <= 9)) {
        bad = 1;
    }
    if (bad) {
        return D_002214C0;
    }
    old = vram_alloc_ptr;
    cbp = old >> 8;
    if (fmt == 0x14) {
        vram_alloc_ptr = old + 0x100;
    } else {
        vram_alloc_ptr = old + 0x400;
    }
    tbp = vram_alloc_ptr >> 8;
    if (s.f4C == s.f50) {
        size = 1 << (s.f50 * 2);
    } else {
        size = 1 << (((s.f4C > 5) ? s.f4C : 6) + ((s.f50 > 5) ? s.f50 : 6));
    }
    if (fmt == 0x14) {
        size >>= 1;
    }
    vram_alloc_ptr += size;
    tbw = s.f4C - 6;
    if (tbw < 0) {
        tbw = 0;
    }
    tbw = 1 << tbw;
    tex0 = tbp | ((u64)tbw << 14) | ((u64)fmt << 20) | ((u64)s.f4C << 26)
         | ((u64)s.f50 << 30) | ((u64)1 << 34) | ((u64)cbp << 37) | ((u64)4 << 61);
    n = D_00221304;
    if (n < 64) {
        D_00237A40[n].f0 = s.f0;
        D_00237A40[n].f4 = 0;
        D_00237A40[n].f5 = h->f10;
        D_00237A40[n].f6 = cbp;
        D_00237A40[n].f8 = s.f4;
        D_00237A40[n].fC = s.f4C;
        D_00237A40[n].fD = s.f50;
        D_00237A40[n].fE = tbp;
        D_00221304 = n + 1;
    }
    return tex0;
}
