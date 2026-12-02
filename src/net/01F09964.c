/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"

typedef struct Type2 Type2;
struct Type2 {
    u32 f0;
    u32 f4;
    u8 *f8;
    s32 fC;
    s32 f10;
    s32 f14;
};
typedef struct Type3 Type3;
struct Type3 {
    u8 *f0;
    s32 f4;
    Type2 *f8;
};
extern void func_01F0C090(char *arg0, s32 arg1);
extern u8 D_0019E470[];

/* Picks a free block from the two-entry table and hands its range out through the third argument. */
s32 func_01F09964(u8 *p, s32 a1, Type3 *out) {
    Type2 *sel;
    s32 ret;
    Type2 *e0;
    Type2 *e1;
    Type2 *e2;
    Type2 *e3;
    u32 t;
    s32 off;
    s32 ge;

    sel = NULL;
    ret = 0;
    e0 = (Type2 *)(p + 0x8B90);
    if (e0->fC == 0 && (e1 = (Type2 *)(p + 0x8BA8), e1->fC == 0)) {
        t = e1->f4;
        if (e0->f4 == 0) {
            sel = t == 0 ? e0 : e1;
        } else if (t == 0) {
            sel = e0;
        } else {
            func_01F0C090((char *)D_0019E470, 0x356);
        }
    } else if (*(s32 *)(p + 0x8B9C) != 0 && (e2 = (Type2 *)(p + 0x8BA8), ge = e2->f4 >= e2->f0, ge == 0)) {
        sel = e2;
    } else if (*(s32 *)(p + 0x8BB4) != 0) {
        e3 = (Type2 *)(p + 0x8B90);
        if (e3->f4 < e3->f0) {
            sel = e3;
        }
    }
    if (sel != NULL) {
        if (sel->f8 == 0) {
            func_01F0C090((char *)D_0019E470, 0x368);
        }
        off = sel->f4;
        ret = 1;
        out->f8 = sel;
        out->f4 = sel->f0 - off;
        out->f0 = sel->f8 + off;
        sel->f10 = ret;
        if (sel->f4 == 0) {
            sel->f14 = *(s32 *)(p + 0x8B8C);
        }
    }
    return ret;
}
