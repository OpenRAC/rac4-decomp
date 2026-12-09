#include "common.h"

extern void func_00158598(s32 arg0);
extern void func_001596D8(void);
extern void func_001582A8(s32, s32, void *, u64);
extern void func_00163960();
extern u8 D_1C2040[];
extern u8 D_1D2200[];

/* Points the record's second word at the table slot, then starts a transfer through the table. */
s32 func_00163A28(s32 *arg0) {
    u8 *g;
    u8 *base;
    s32 (*tab)[2];
    s32 t0;

    g = D_1D2200;
    func_00158598(*(s32 *)(g + 0x9C));
    func_001596D8();
    *(u8 **)(arg0 + 1) = g + 0x9C;
    *(u32 *)(g + 0x9C) = 0xFFFFFFFFU;
    base = D_1C2040;
    base += 0x8000;
    t0 = *(s32 *)(base + 0x4BB4);
    tab = (s32 (*)[2])(base + 0x5410);
    func_001582A8(tab[arg0[0]][0] + t0, 0, (void *)func_00163960, (u64)((u64)((s64)(s32)arg0 << 0x20) >> 0x20));
    return 1;
}
