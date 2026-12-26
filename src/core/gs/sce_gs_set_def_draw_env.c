/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    u64 b0 : 1;
    u64 pad : 63;
} Type1;
typedef struct {
    u64 f0;
    u64 f8;
    u64 f10;
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
    Type1 f40;
    u64 f48;
    Type1 f50;
    u64 f58;
    Type1 f60;
    u64 f68;
    u64 f70;
    u64 f78;
} Type2;

extern s16 sceGszbufaddr(s16 psm, s16 w, s16 h);

/* Builds the default drawing environment for a w by h frame. */
s32 sce_gs_set_def_draw_env(Type2 *draw, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm)
{
    draw->f8 = 0x4C;
    draw->f0 = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw->f18 = 0x4E;
    if (ztest == 0) {
        draw->f10 = (u64)sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->f10 = (u64)sceGszbufaddr(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw->f28 = 0x18;
    draw->f20 = ((0x800L - (s16)(w >> 1)) << 4) | ((0x800L - (s16)(h >> 1)) << 36);
    draw->f38 = 0x40;
    draw->f30 = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    draw->f48 = 0x1A;
    draw->f40.b0 = 1;
    draw->f58 = 0x46;
    draw->f50.b0 = 1;
    draw->f68 = 0x45;
    if (psm & 2) {
        draw->f60.b0 = 1;
    } else {
        draw->f60.b0 = 0;
    }
    draw->f78 = 0x47;
    if (ztest) {
        draw->f70 = ((u64)(ztest & 3) << 17) | 0x10000;
    } else {
        draw->f70 = 0x30000;
    }
    CpuSync();
    return 8;
}
