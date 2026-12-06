/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12EDD0.c (func_0012EFA0). */
typedef struct { u32 f0; s32 *f4; u8 *f8; s32 fC; u8 pad10[0xC]; } Slot_12EFA0;
typedef struct { Slot_12EFA0 s[4]; } Chan_12EFA0;
typedef struct { u32 src; u32 dest; s32 size; s32 attr; } Dma_12EFA0;
extern Chan_12EFA0 D_001AF010[];
extern s32 D_00167C1C;
extern char D_001950C8[];

s32 func_0013B510(s32 ch, s32 n) {
    extern s32 func_00126F40(s32);
    extern void func_00127438(void *, void *);
    extern s32 func_00126F60();
    Dma_12EFA0 dmat[16];
    s32 *q;
    s32 v;
    s32 id;
    u8 *buf;
    q = D_001AF010[ch].s[n].f4;
    if (D_001AF010[ch].s[n].fC != 0) {
        if (func_00126F40(D_001AF010[ch].s[n].fC) >= 0) {
            if (D_00167C1C != 0) {
                func_001294F0(D_001950C8);
            }
            return 0;
        }
    }
    v = *q + 1;
    buf = D_001AF010[ch].s[n].f8;
    *q = v;
    buf += (v & 1) << 5;
    func_00127438(q, (u8 *)q + 0x1F);
    dmat[0].dest = (u32)buf;
    dmat[0].src = (u32)q;
    dmat[0].size = 0x20;
    dmat[0].attr = 0;
    id = func_00126F60(dmat, 1);
    if (id == 0) {
        if (D_00167C1C != 0) {
            func_001294F0(D_001950C8);
        }
        return 0;
    }
    D_001AF010[ch].s[n].fC = id;
    return 1;
}
