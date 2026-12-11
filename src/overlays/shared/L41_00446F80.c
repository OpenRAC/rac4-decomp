#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    s32 f14;
    u8 pad18[0x16];
    s16 f2E;
    u8 pad30[0x45];
    u8 f75;
    s16 f76;
    u8 pad78[0x10];
    s32 f88;
    s32 f8C;
} Type1;

typedef struct {
    s32 f0[5];
} Type2;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern s32 func_00446418(s32);
extern s32 func_00446C68(u8 *);
extern s32 func_00446D08(u8 *);
extern s32 func_00446DC8(u8 *);
extern void func_00446DF0(u8 *, s32, s32);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_006FDE10(s32);
extern void func_L41_00446C90(void *target, int value_a, int value_b);
extern void func_L41_00446D30(void *target, int value_a, int value_b, int value_c);
extern s32 func_L41_00446E70(s32 arg0);
extern s32 D_002204B0;
extern Type2 D_0038E418;
extern Type3 D_00172160;
extern s8 *D_0021DFF0;

/* Advances the state of the object's linked entry when a1 is zero; returns 0. */
s32 func_L41_00446F80(u8 *a0, s32 a1) {
    Type1 *e;
    Type2 tmp;
    s32 f8c;
    s32 t;
    s32 r;
    s32 i;
    s32 flag;
    s32 v;

    e = *(Type1 **)(a0 + 0xAC);
    if (a1 != 0) {
        return 0;
    }
    f8c = e->f8C;
    t = D_002204B0;
    if (f8c != t) {
        if (func_00446C68(a0) == 0) {
            if (D_00172160.f218 - e->f88 >= 0x97) {
                func_L41_00446C90(a0, e->f8C, e->f2E);
                e->f8C = t;
            }
        }
    }
    if (D_0021DFF0[0x30] != 0 && e->f75 == 0) {
        tmp = D_0038E418;
        flag = 0;
        r = func_L00_005E60A0(0x64);
        for (i = 0; i < 5 && flag == 0; i++) {
            if (r < tmp.f0[i]) {
                switch (i) {
                case 0:
                    if (func_L00_006FDE10(0x11) != 0) {
                        e->f0 = 3;
                        flag = 1;
                        e->f10 = 0x10;
                        e->f14 = 0;
                    }
                    break;
                case 1:
                    e->f0 = 3;
                    e->f10 = func_L41_00446E70(-1);
                    if (e->f10 != -1) {
                        flag = 1;
                    }
                    e->f14 = 0;
                    break;
                case 2:
                    e->f0 = 2;
                    flag = 1;
                    break;
                case 3:
                    e->f0 = 1;
                    flag = 1;
                    break;
                case 4:
                    e->f0 = 1;
                    flag = 1;
                    break;
                }
            }
            if (flag == 0) {
                r -= tmp.f0[i];
                if (r < 0) {
                    r = 0;
                }
            }
        }
        if (e->f0 == 3 && e->f10 == -1) {
            e->f0 = 2;
        }
        if (func_00446D08(a0) == 0) {
            func_L41_00446D30(a0, e->f0, e->f10, e->f14);
            e->f75 = 1;
        }
    }
    if (e->f0 == 3) {
        if (func_L00_006FDE10(func_00446418(e->f10)) == 0) {
            s32 next = func_L41_00446E70(e->f10);
            if (next == e->f10) {
                next = 0;
            }
            if (func_00446DC8(a0) == 0) {
                func_00446DF0(a0, next, 0);
            }
        }
    }
    if (e->f0 == 4 && e->f76 <= 0) {
        v = func_L41_00446E70(e->f10);
        if (v > 0 && func_00446DC8(a0) == 0) {
            func_00446DF0(a0, v, 0);
        }
        e->f76 = 0x258;
    }
    return 0;
}
