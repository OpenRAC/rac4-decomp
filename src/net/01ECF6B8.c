/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct B16 {
    u8 b[16];
} B16;
typedef struct Ent {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    B16 f10;
} Ent;
typedef struct Ctx {
    char pad0[0xF8];
    u32 fF8;
    u32 fFC;
    char pad100[0x114 - 0x100];
    u32 f114;
    char pad118[0x168 - 0x118];
    Ent *f168;
} Ctx;

extern Ctx *D_00167F38;
extern u32 D_00169B38;
extern s32 *D_001B73D8;

/* Reserves the next entry in the context's table and records its index through arg0. */
s32 func_01ECF6B8(u32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, B16 *arg5) {
    s32 acc;
    u32 i;
    u32 n;
    u32 cnt;
    Ent *p;
    Ent *e;

    acc = 0;
    if (arg0 == 0) {
        return 0x17;
    }
    if (arg1 < 0) {
        return 0x17;
    }
    if (arg2 <= 0) {
        return 0x17;
    }
    if (arg4 <= 0) {
        return 0x17;
    }
    cnt = D_00167F38->fFC;
    if (D_00169B38 >= cnt) {
        return 8;
    }
    n = D_00167F38->f114;
    if (n >= D_00167F38->fF8 * cnt) {
        return 8;
    }
    for (i = 0; i < D_00169B38; i++) {
        p = &D_00167F38->f168[n - D_00169B38 + i];
        acc += p->f4 * p->f8;
    }
    acc += arg2 * arg4;
    if ((u32)acc >= 0x1DB) {
        return 0x1F;
    }
    e = D_00167F38->f168 + D_00167F38->f114;
    if (e == 0) {
        return 0xA;
    }
    e->f0 = arg1;
    e->f4 = arg2;
    e->fC = arg3;
    e->f8 = arg4;
    if (arg5 != 0) {
        e->f10 = *arg5;
    }
    D_001B73D8[D_00169B38] = D_00167F38->f114;
    *arg0 = D_00169B38;
    D_00169B38++;
    D_00167F38->f114++;
    return 0;
}
