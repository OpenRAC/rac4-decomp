#include "common.h"

extern s32 D_00221858;
extern void func_L00_00775680(u8 *arg0, u8 *arg1);
extern void *func_L00_007756B0(void *arg0, u32 arg1);

typedef struct Type1 {
    s32 f0;
    s32 f4;
    void *f8;
    u32 fC;
} Type1;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type2;

typedef struct Type3 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void *f20;
    u32 f24;
    u32 f28;
} Type3;

void func_L00_00775CF0(s32 a0, s32 a1, s32 arg2, Type3 *arg3) {
    Type2 *h;
    Type2 *e;
    u32 s1;
    u32 s4;
    s32 s3;
    s32 s5;
    s32 t;

    if (arg2 == 0) {
        h = (Type2 *)arg3->f20;
        if (h->f0 == D_00221858) {
            s1 = h->f8;
            s4 = 0;
            s5 = s1;
            h->fC = s1;
            if (s4 < s1) {
                s3 = s1 - 1;
                do {
                    e = (Type2 *)func_L00_007756B0(arg3->f20, s3);
                    e->f20 = s5;
                    t = e->f0 & 0x140;
                    e->f18 = 0;
                    e->f0 = t;
                    if (t == 0) {
                        func_L00_00775680((u8 *)arg3->f20, (u8 *)e);
                        e->f0 = 0;
                    } else if (s4 < s1) {
                        s1 = s4;
                    }
                    s4 += 1;
                    s3 -= 1;
                } while (s4 < s5);
            }
            arg3->f28 = s1;
            arg3->f1C = 4;
            arg3->f18 = arg3->f14 ^ 1;
        } else {
            arg3->f1C = 1;
            arg3->f18 = arg3->f14;
        }
    } else {
        arg3->f1C = 3;
    }
    arg3->f24 = 0xFFFFFFFFU;
}
