#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Type1 {
    u64 f0;
    u16 f8;
    u16 fA;
    u8 fC;
    u8 fD;
    s16 fE;
} Type1;

typedef struct Type2 {
    u8 *f0;
    u8 f4;
    u8 f5;
    s16 f6;
    u8 *f8;
    u8 fC;
    u8 fD;
    s16 fE;
} Type2;

extern Type1 D_00237E40[];
extern Type2 D_00237A40[];
extern s32 vram_alloc_ptr;
extern s32 D_00220A5C;
extern s32 D_00221304;
extern u8 *D_0022130C__pal;
extern u64 func_004FC560(s32);

/* Returns the 64-bit texture setup word of entry idx, allocating its texture and palette area on first use. */
u64 func_004495D8(s32 idx) {
    s32 w;
    s32 cbp;
    s32 tbp;
    s32 n;

    if (idx < 0) {
        return func_004FC560(idx);
    }
    if (D_00237E40[idx].f0 == 0) {
        w = D_00237E40[idx].fC - 6;
        if (w < 0) {
            w = 0;
        }
        cbp = vram_alloc_ptr >> 8;
        vram_alloc_ptr += 0x400;
        tbp = vram_alloc_ptr >> 8;
        vram_alloc_ptr += 1 << (D_00237E40[idx].fC + D_00237E40[idx].fD);
        D_00237E40[idx].f0 = (u64)tbp | ((u64)(1 << w) << 14) | ((u64)D_00237E40[idx].fE << 20) |
                             ((u64)D_00237E40[idx].fC << 26) | ((u64)D_00237E40[idx].fD << 30) | ((u64)1 << 34) |
                             ((u64)cbp << 37) | ((u64)4 << 61);
        if (vram_alloc_ptr > 0x400000 - D_00220A5C) {
            return D_00237E40[idx].f0;
        }
        n = D_00221304;
        if (n < 0x40) {
            D_00237A40[n].f0 = D_0022130C__pal + (D_00237E40[idx].fA << 6);
            D_00237A40[n].f4 = 0;
            D_00237A40[n].f5 = 0x93;
            D_00237A40[n].f6 = cbp;
            D_00237A40[n].f8 = D_0022130C__pal + (D_00237E40[idx].f8 << 6);
            D_00237A40[n].fC = D_00237E40[idx].fC;
            D_00237A40[n].fD = D_00237E40[idx].fD;
            D_00237A40[n].fE = tbp;
            D_00221304 = n + 1;
        }
    }
    return D_00237E40[idx].f0;
}
