/* PAL SCES_532.85 near miss. BYTES 22/516 (12 words differ).
 * First differing words at +0x4, +0x8, +0x18, +0x28.
 * Review the control flow and delay slots.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00756128 nonmatching/pal/l00_multiplayer_menu/func_L00_00756128.c --diff
 */
#include "common.h"

typedef struct Vt {
    u8 p0[0x24];
    void (*f24)(void *, s32, s32);
} Vt;
typedef struct Ctl {
    u8 p0[0x58];
    Vt *f58;
} Ctl;
typedef struct Ent {
    u8 p0[0x1C];
    s32 f1C;
} Ent;
typedef struct List {
    s32 f0, f4;
    Ent **f8;
} List;
typedef struct St {
    u8 f0;
    u8 p1[3];
    s32 f4;
    u8 f8;
    u8 p9[7];
    s32 f10;
    u8 p14[0x1C];
    List f30[1];
} St;
typedef struct G {
    u8 p0[0x34];
    s32 *f34;
    u8 p38[0x14];
    St *f4C;
} G;
extern G *D_002234A4;
typedef struct Obj {
    u8 p0[0xF8];
    Ctl *fF8, *fFC;
    u8 p100[4];
    Ctl *f104, *f108;
    u8 p10C[0x154];
    s32 f260;
    u8 p264[0x1B];
    u8 f27F;
    u8 p280[4];
    u8 f284;
    u8 p285[3];
    s32 f288;
} Obj;

void func_L00_00756128(Obj *arg0) {
    G *g = D_002234A4;
    St *st = g->f4C;
    s32 cur, want, n, i, m;
    List *list;
    u8 found;
    s64 enabled;
    Ctl *ctl;

    cur = st->f10;
    if (cur == arg0->f288)
        return;
    arg0->f288 = cur;
    enabled = 0;
    list = NULL;
    if (st->f0) {
        n = st->f4;
        if (n >= 0)
            list = &st->f30[n];
    }
    if (list && !st->f8)
        enabled = 1;
    if (!(u8)enabled || *g->f34 == (want = arg0->f260)) {
        ctl = arg0->f104;
        ctl->f58->f24(ctl, 3, 0);
        ctl = arg0->f108;
        ctl->f58->f24(ctl, 0, 0);
        return;
    }
    found = 0;
    list = NULL;
    if (st->f0) {
        n = st->f4;
        if (n >= 0)
            list = &st->f30[n];
    }
    if (list) {
        for (i = 0; i < list->f4; i++) {
            if (list->f8[i]->f1C == want) {
                found = 1;
                break;
            }
        }
    }
    arg0->f284 = found;
    if (arg0->f284) {
        ctl = arg0->f104;
        ctl->f58->f24(ctl, 0, 0);
        ctl = arg0->f108;
        ctl->f58->f24(ctl, 4, 0);
        ctl = arg0->fF8;
        ctl->f58->f24(ctl, 3, 0);
    } else {
        ctl = arg0->f104;
        m = 4;
        if (arg0->f27F)
            m = 3;
        ctl->f58->f24(ctl, m, 0);
        ctl = arg0->f108;
        ctl->f58->f24(ctl, 0, 0);
    }
    if (!arg0->f27F) {
        ctl = arg0->fFC;
        m = 4;
        if (arg0->f284)
            m = 3;
        ctl->f58->f24(ctl, m, 0);
    }
}
