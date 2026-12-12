/* cflags: -mno-split-addresses */
#include "common.h"

/* C adapted from rac3-decomp func_L39_006DE548 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0). */

typedef struct {
    char _p0[0x1C];
    s32 f1C;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    Type1 **f8;
} Type2;

typedef struct {
    char _p0[0x3D0];
    u8 f3D0;
    char _p3D1[0x3D4 - 0x3D1];
    s32 f3D4;
    char _p3D8[0x3E8 - 0x3D8];
    Type2 f3E8[1];
} Type3;

typedef struct {
    u8 f0;
    char _p1[0x4 - 0x1];
    s32 f4;
    char _p8[0x28 - 0x8];
    Type2 f28[1];
} Type4;

typedef struct {
    char _p0[0x34];
    s32 *f34;
    Type4 *f38;
    Type3 *f3C;
} Type5;

extern Type5 *D_002233A4[];

s32 func_L00_0077C818(s32 arg0) {
    Type5 *g = D_002233A4[0];
    s32 *self = g->f34;
    Type4 *b = g->f38;
    Type3 *a = g->f3C;
    Type2 *listA;
    Type2 *listB;
    s32 foundA;
    s32 foundB;
    s32 i;
    s8 inA;
    s8 inB;
    s32 ret;

    foundA = 0;
    listA = 0;
    if (a->f3D0 != 0 && a->f3D4 >= 0) {
        listA = &a->f3E8[a->f3D4];
    }
    if (listA != 0) {
        for (i = 0; i < listA->f4; i++) {
            if (listA->f8[i]->f1C == arg0) {
                foundA = 1;
                break;
            }
        }
    }
    inA = foundA;
    foundB = 0;
    listB = 0;
    if (b->f0 != 0 && b->f4 >= 0) {
        listB = &b->f28[b->f4];
    }
    if (listB != 0) {
        for (i = 0; i < listB->f4; i++) {
            if (listB->f8[i]->f1C == arg0) {
                foundB = 1;
                break;
            }
        }
    }
    inB = foundB;
    if (inA && inB) {
        ret = 3;
    } else if (inA) {
        ret = 2;
    } else if (inB) {
        ret = 1;
    } else if (arg0 == *self) {
        ret = 3;
    } else {
        ret = 0;
    }
    return ret;
}
