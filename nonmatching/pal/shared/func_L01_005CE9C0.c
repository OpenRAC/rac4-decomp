/* cflags: @divpad */
/* Not matched: PAL SCES_532.85.
 * BYTES 19/252 (7 words differ).
 * Same instructions and size: retail hoists `lui $a0, %hi(D_00285A90)` to just after the
 * store of the func_00472560 result (e->unk8), before the sb of sub->unk2; ours emits it
 * as `lui $v0` right before the lw, which shifts 7 words. Statement orders, a ternary index
 * and -O2 -G8 did not move it.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_005CE9C0 nonmatching/pal/shared/func_L01_005CE9C0.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
} Sub9C0;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s16 unkA;
    f32 unkC;
    u128 unk10;
    Sub9C0 unk20;
} Effect9C0;

extern Effect9C0 *func_00491450(s32);
extern s32 func_00472560(s32);
extern u8 *D_00285A90;
f32 D_0021EDB4 = 0;

/* Allocates an effect (type 0x3E): vector at +0x10, range 30000, colour and sub-record from kind/extra/count. */
Effect9C0 *func_L01_005CE9C0(u128 *src, s32 count, s32 kind, s32 extra)
{
    Effect9C0 *e = func_00491450(0x3E);

    if (e != NULL) {
        Sub9C0 *sub;

        e->unk10 = *src;
        e->unkC = 30000.0f;
        e->unk4 = 0x7F7F4040;
        e->unk9 = 0x44;
        e->unk3 = 0x48;
        sub = &e->unk20;
        D_0021EDB4 = 30000.0f;
        e->unk8 = func_00472560(0xFF);
        sub->unk2 = kind;
        sub->unk3 = extra;
        if (kind >= 2) {
            kind = 0;
        }
        e->unk2 = D_00285A90[kind];
        e->unkA = count;
        e->unk20.unk0 = 127.0f / count;
    }
    return e;
}
