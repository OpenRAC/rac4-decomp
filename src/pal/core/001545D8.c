/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u16 fE;
} Item;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0xF0];
} Entry;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad44[0x38];
    void *f7C;
    void *f80;
    s32 f84;
    Entry e[4];
} Type1;

typedef struct {
    u16 f0;
    u16 f2;
    Item items[1];
} Out;

extern Type1 D_1BCC28;
extern s32 func_00155438__pal(Item *, void *, s32);

/* Checks entry arg0 (1-based) is in state 4, then stores func_00155438__pal of each item of arg1 with type 1 or 3 into arg2[1..5] and the count into arg2[0]. */
s32 func_001545D8__pal(s32 arg0, Out *arg1, s32 *arg2) {
    s32 ret;
    s32 i;
    s32 n;
    Entry *e;

    n = 0;
    arg0--;
    if (arg0 > D_1BCC28.f40 || arg0 < 0 || arg1 == NULL || arg2 == NULL) {
        return 0x80000004;
    }
    *arg2 = 0;
    e = &D_1BCC28.e[arg0];
    switch (e->f1C) {
    case 4:
        ret = 1;
        break;
    case 1:
    case 2:
        ret = 0x8000000F;
        break;
    case 6:
        ret = 0x80000006;
        break;
    default:
        ret = 0x80000000;
        break;
    }
    if (ret != 1) {
        return ret;
    }
    if (arg1->f0 & 0x8000) {
        return 0x8000000E;
    }
    for (i = 0; i < arg1->f2; i++) {
        switch (arg1->items[i].fC) {
        case 1:
        case 3:
            if (n >= 5) {
                return 0x8000000D;
            }
            arg2[n + 1] = func_00155438__pal(&arg1->items[i], D_1BCC28.f7C, D_1BCC28.f84);
            n++;
            break;
        case 2:
            break;
        }
    }
    *arg2 = n;
    return 0;
}
