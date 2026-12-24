/* Not matching yet: BYTES 54/1016 (tools/try_func.py func_00423C48 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
extern void func_00422CB0(u8 *);
extern void func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_00473A88(void *, s32, s32);
extern s32 func_00472560(s32);
extern void func_004239C8(u8 *, void *);
extern void func_004236D0(u8 *, void *);
extern void func_004234F8(u8 *, void *, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_004534D0(void *);
extern void func_00476D60(vu0_q *, vu0_q *);
extern void func_0046BDD0(void *);
s32 D_0021E604 = 0;
s32 D_0021E608 = 0;
s32 D_0021E60C = 0;
s32 D_0021E624 = 0;
f32 D_0021E610 = 0;
f32 D_0021E614 = 0;
f32 D_0021E618 = 0;
f32 D_0021E61C = 0;
f32 D_0021E620 = 0;
f32 D_0021E628 = 0;
f32 D_0021E62C = 0;
f32 D_0021E630 = 0;
f32 D_0021E638 = 0;
extern vu0_q D_002212B0;

/* a x b, keeping the old w lane. */
static __inline__ vu0_q cross_of(vu0_q old, vu0_q a, vu0_q b) {
    s32 acc;
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(old) : "l"(acc), "j"(b), "j"(a));
    return old;
}

/* Runs one eruption effect: emits dust while it rises, then bursts and removes itself. */
void func_00423C48(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q tint;

    switch (moby[0x20]) {
    case 0:
        tint = D_002212B0;
        func_00422CB0(moby);
        func_0041B500(*(vu0_q *)(moby + 0x10), 0, 0x14, 2, 0xA, 0x14, 0, 2,
                      0.45f, 0.0f, *(f32 *)(vars + 0xC0), 5.0f,
                      0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                      0x280000FF, 0x3064FF, 0, 0, 0, tint);
        func_00473A88(moby, 1, -1);
        *(s32 *)(vars + 0xB0) = D_0021E604;
        break;
    case 1: {
        s32 j;
        u8 *point;
        u8 *timer;
        j = 0;
        timer = vars + 0xB0;
        point = vars + 0x20;
        for (; j < 8; j++, point += 0x10) {
            f32 rate, scale;
            if (j < 3 && !func_00472560(D_0021E60C) && !func_00472560(2)) {
                func_004239C8(moby, point);
                func_004236D0(moby, point);
            }
            rate = D_0021E618;
            scale = 2.0f;
            if (vars[0xBE]) {
                rate *= 0.7f;
                scale = 0.5f;
            }
            if (!(*(s32 *)(vars + 0xB4) & 8) && !func_00472560(2)) {
                func_004234F8(moby, point, *(s16 *)(vars + 0xAC), 2, 3, vars, D_0021E610, D_0021E614, rate, scale, 0.8f,
                              *(f32 *)(vars + 0xA8) * D_0021E620, D_0021E61C);
            }
        }
        if (func_004534D0(timer)) {
            func_00473A88(moby, 2, -1);
            *(s32 *)(vars + 0xB0) = D_0021E608;
        }
        break;
    }
    case 2: {
        s32 i;
        f32 rate;
        u8 *timer;
        if (*(s32 *)(vars + 0xB0) > D_0021E608 - 4) {
            vu0_q a[4];
            vu0_q e;
            vu0_q *m = a;
            m[2] = *(vu0_q *)vars;
            m[0] = *(vu0_q *)(vars + 0x10);
            m[1] = cross_of(*(vu0_q *)(vars + 0x10), *(vu0_q *)vars, *(vu0_q *)(vars + 0x10));
            qzero(&m[3]);
            func_00476D60(m, &e);
        }
        rate = D_0021E630;
        if (vars[0xBE]) {
            rate *= 1.35f;
        }
        timer = vars + 0xB0;
        for (i = 7; i >= 0; i--) {
            if (!func_00472560(D_0021E624)) {
                if (func_00472560(2)) {
                    func_004234F8(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, D_0021E628, D_0021E62C, rate, 0.25f,
                                  *(f32 *)(vars + 0xA4), *(f32 *)(vars + 0xA8), D_0021E638);
                } else {
                    func_004234F8(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, D_0021E628, D_0021E62C, rate, 0.5f,
                                  *(f32 *)(vars + 0xA4) * 0.75f, *(f32 *)(vars + 0xA8), D_0021E638);
                }
            }
        }
        if (func_004534D0(timer)) {
            func_00473A88(moby, 4, -1);
        }
        break;
    }
    case 3:
        break;
    case 4:
        func_0046BDD0(moby);
        break;
    }
}
