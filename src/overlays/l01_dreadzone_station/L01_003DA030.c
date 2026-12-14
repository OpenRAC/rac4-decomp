/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
extern void func_L01_003DA310(vu0_q, f32);
extern void func_L01_003DA480(vu0_q, f32);
extern void func_L01_003DA5D8(vu0_q, f32);
extern f32 D_222A60[2];
extern s32 D_0021DDB8;
typedef struct { u8 pad[0x80]; s32 f80; } Type1;

/* Update a timer and dispatch effects using the object's position. */
void func_L01_003DA030(u8 *a0, u8 *a1) {
    Type1 *fAC = *(Type1 **)(a0 + 0xAC);
    s32 idx = -1;
    s32 neg;
    s32 i;
    s32 ticks;
    if (a1[0x266D] != 0) {
        u8 *f14 = *(u8 **)(a1 + 0x14);
        idx = (*(s32 (**)(u8 *))(f14 + 0x4C))(a1);
    }
    if (idx != -1) {
        f32 *p = &D_222A60[idx];
        if (*p > 0.0f) {
            *p -= 0.05f;
            if (*p < 0.0f) *p = 0.0f;
        }
    }
    neg = 0;
    if (fAC->f80 == 0) return;
    if (fAC->f80 < 0) {
        fAC->f80 = -fAC->f80;
        neg = 1;
    }
    if (D_0021DDB8 % 10 == 0) {
        if (neg) {
            i = 99;
            do {
                --i;
                func_L01_003DA310(*(vu0_q *)(a1 + 0xA0), 1.0f);
            } while (i >= 0);
        } else {
            i = 99;
            do {
                --i;
                func_L01_003DA480(*(vu0_q *)(a1 + 0xA0), 1.0f);
            } while (i >= 0);
        }
    }
    i = 0;
    ticks = fAC->f80;
    while ((f32)i < (f32)((90 - ticks) / 6) * 0.5f) {
        i++;
        func_L01_003DA5D8(*(vu0_q *)(a1 + 0xA0), 1.0f - ((60.0f - (f32)ticks) / 60.0f) * 0.75f);
        ticks = fAC->f80;
    }
    if (fAC->f80 == 0 && idx != -1 && !neg)
        D_222A60[idx] = 0.6f;
    if (neg) {
        if (fAC->f80 == 55 && idx != -1)
            D_222A60[idx] = 0.6f;
    }
    if (neg) fAC->f80 = -fAC->f80;
}
