/* PAL donor: src/pal/game/005430B0.c at 8e231cec7c327fd25dfc1ca259a3ffe87f17ea50. */
#include "common.h"
typedef struct {
    u8 pad0[0x250];
    u8 running;
    u8 pad251[7];
    s32 mode;
} Profile;

extern Profile D_00172160;

typedef struct {
    u8 pad000[0x64];
    s32 x64;
    u8 pad068[0x51C - 0x68];
    f32 x51C[10];
} Stats005430B0;

extern s32 D_00220BD8;
extern s32 *D_0021DDA4;
extern u8 *D_003367B8[10];
typedef struct { u8 b[0x31F0]; } Pl005430B0;
extern Pl005430B0 D_00339500[];
extern Stats005430B0 D_00354630;
extern void func_005162C8(u8 *);
extern void func_00516140(u8 *);
extern void func_005160D8(u8 *);
extern s32 func_00526470(u8 *);
extern s32 func_0053F550(void *);
extern s32 func_00472560(s32);
extern void func_0045D950(s32, s32, s32);

void func_00541B68(void) {
    u8 *pl;
    u8 *cur;
    Pl005430B0 *e;
    s32 i;
    s32 found;
    s32 k;

    if (D_00220BD8 >= 0) {
        cur = D_003367B8[D_00220BD8];
        if (cur != NULL) {
            if (*(s32 *)(cur + 0x2F14) != 1 || *(f32 *)(cur + 0x2F24) != 200.0f) {
                func_005162C8(cur);
            }
            e = D_00339500;
            for (i = 0; i < *D_0021DDA4;) {
                if ((u8 *)e == cur) {
                    func_0045D950(0x2F6E, 0x64F, 2);
                } else {
                    func_0045D950(0x2F71, 0x652, 2);
                }
                i++;
                e = &D_00339500[i];
            }
        }
    }
    for (i = 0; i < 10; i++) {
        u8 *p = D_003367B8[i];
        if (p != NULL && *(s32 *)(p + 0x2F10) != D_00220BD8
            && (*(s32 *)(p + 0x2F14) == 1 || *(f32 *)(p + 0x2F24) == 200.0f)) {
            func_00516140(p);
        }
    }
    found = 0;
    for (k = 0; k < 10; k++) {
        u8 *q = D_003367B8[k];
        if (q != NULL && *(s32 *)(q + 0x2F14) == 1 && *(f32 *)(q + 0x2F24) == 200.0f) {
            Profile *pr = &D_00172160;
            if (*(f32 *)(q + 0x2F60) < (f32)*(s16 *)((u8 *)pr + 0x1608)
                || pr->mode != 0) {
                found = 1;
                if (D_00354630.x64 == 0) {
                    D_00354630.x51C[k] += (1.0f / 60.0f);
                }
                break;
            }
        }
    }
    if (D_00172160.running == 0 || found) {
        return;
    }
    i = func_00472560(10);
    pl = D_003367B8[i];
    if (pl == NULL || func_00526470(pl) == 0 || *(f32 *)(pl + 0x2E20) <= 0.0f) {
        return;
    }
    {
        s32 t = *(s32 *)(pl + 0x25CC);
        if (t == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E
            || t == 0x7F || t == 0x94 || t == 0x99) {
            return;
        }
    }
    if (func_0053F550(pl) == 0) {
        func_005160D8(pl);
    }
}
