#include "common.h"

extern s32 D_002233A4;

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
    s32 f0;
    s32 f4;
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

typedef struct Obj {
    u8 p0[0xF8];
    Ctl *fF8;
    Ctl *fFC;
    u8 p100[4];
    Ctl *f104;
    Ctl *f108;
    u8 p10C[0x154];
    s32 f260;
    u8 p264[0x1B];
    u8 f27F;
    u8 p280[4];
    u8 f284;
    u8 p285[3];
    s32 f288;
} Obj;

typedef struct Ready {
    u8 active;
} Ready;

static __inline__ List *current_list(St *st) {
    List *list = 0;

    if (st->f0 != 0 && st->f4 >= 0) {
        list = &st->f30[st->f4];
    }
    return list;
}

/* Refreshes the cached revision at 0x288 and sets the modes of the controls to match the entry at 0x260. */
void func_L00_007513B8(Obj *arg0) {
    G *g = (G *)D_002233A4;
    St *st = g->f4C;
    s32 i;
    List *list;
    Ready ready;
    u8 found;
    Ctl *ctl;

    ready.active = 0;
    if (st->f10 != arg0->f288) {
        arg0->f288 = st->f10;
        list = current_list(st);
        if (list != 0) {
            if (st->f8 == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active || *g->f34 == arg0->f260) {
            ctl = arg0->f104;
            ctl->f58->f24(ctl, 3, 0);
            ctl = arg0->f108;
            ctl->f58->f24(ctl, 0, 0);
            return;
        }
        found = 0;
        list = current_list(st);
        if (list != 0) {
            for (i = 0; i < list->f4; i++) {
                if (list->f8[i]->f1C == arg0->f260) {
                    found = 1;
                    break;
                }
            }
        }
        arg0->f284 = found;
        if (arg0->f284 != 0) {
            ctl = arg0->f104;
            ctl->f58->f24(ctl, 0, 0);
            ctl = arg0->f108;
            ctl->f58->f24(ctl, 4, 0);
            ctl = arg0->fF8;
            ctl->f58->f24(ctl, 3, 0);
        } else {
            ctl = arg0->f104;
            ctl->f58->f24(ctl, arg0->f27F != 0 ? 3 : 4, 0);
            ctl = arg0->f108;
            ctl->f58->f24(ctl, 0, 0);
        }
        if (arg0->f27F == 0) {
            ctl = arg0->fFC;
            ctl->f58->f24(ctl, arg0->f284 != 0 ? 3 : 4, 0);
        }
    }
}
