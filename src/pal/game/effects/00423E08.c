/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
extern void func_00422E58(u8 *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_00474368(void *, s32, s32);
extern s32 func_00472E40(s32);
extern void func_00423B70(u8 *, void *);
extern void func_00423878(u8 *, void *);
extern void func_004236A0(u8 *, void *, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_00453CE8(void *);
extern void func_00477680__pal(vu0_q *, vu0_q *);
extern void func_0046C6B0(void *);
s32 D_0021E684 = 15;
s32 D_0021E688 = 10;
s32 D_0021E68C = 8;
s32 D_0021E6A4 = 2;
f32 D_0021E690 = 0.3f;
f32 D_0021E694__pal = 0.6f;
f32 D_0021E698 = 1.5f;
f32 D_0021E69C = 1.4f;
f32 D_0021E6A0 = 0.7f;
f32 D_0021E6A8 = 0.3f;
f32 D_0021E6AC = 0.8f;
f32 D_0021E6B0 = 0.5f;
f32 D_0021E6B8 = 1.8f;
extern vu0_q D_L00_00222390;

/* Runs one eruption effect: emits dust while it rises, then bursts and removes itself. */
void func_00423E08(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q tint;
    u8 *timer;

    switch (moby[0x20]) {
    case 0:
        func_00422E58(moby); tint = D_L00_00222390;
        explosion_spawn(*(vu0_q *)(moby + 0x10), 0, 0x14, 2, 0xA, 0x14, 0, 2,
                      0.45f, 0.0f, *(f32 *)(vars + 0xC0), 5.0f,
                      0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                      0x280000FF, 0x3064FF, 0, 0, 0, tint);
        func_00474368(moby, 1, -1);
        *(s32 *)(vars + 0xB0) = (D_0021E684 * 5 + 2) / 6;
        break;
    case 1: {
        s32 j;
        u8 *point;
        j = 0;
        timer = vars + 0xB0;
        point = vars + 0x20;
        for (; j < 8; j++, point += 0x10) {
            f32 rate, scale;
            if (j < 3 && !func_00472E40(D_0021E68C) && !func_00472E40(2)) {
                func_00423B70(moby, point);
                func_00423878(moby, point);
            }
            rate = D_0021E698;
            scale = 2.0f;
            if (vars[0xBE]) {
                rate *= 0.7f;
                scale = 0.5f;
            }
            if (!(*(s32 *)(vars + 0xB4) & 8) && !func_00472E40(2)) {
                func_004236A0(moby, point, *(s16 *)(vars + 0xAC), 2, 3, vars, D_0021E690, D_0021E694__pal, rate, scale, 0.8f,
                              *(f32 *)(vars + 0xA8) * D_0021E6A0, D_0021E69C);
            }
        }
        if (func_00453CE8(timer)) {
            func_00474368(moby, 2, -1);
            *(s32 *)(vars + 0xB0) = (D_0021E688 * 5 + 2) / 6;
        }
        break;
    }
    case 2: {
        s32 i;
        f32 rate;
        if (*(s32 *)(vars + 0xB0) > (D_0021E688 * 5 + 2) / 6 - 4) {
            vu0_q a[4];
            vu0_q e, second;
            vu0_q *m = a;
            m[2] = *(vu0_q *)vars;
            m[0] = *(vu0_q *)(vars + 0x10);
            second = *(vu0_q *)vars;
            m[1] = vu0_cross_xyz(*(vu0_q *)(vars + 0x10), second, *(vu0_q *)(vars + 0x10));
            qzero(&m[3]);
            func_00477680__pal(m, &e);
        }
        rate = D_0021E6B0;
        if (vars[0xBE]) {
            rate *= 1.35f;
        }
        timer = vars + 0xB0;
        for (i = 7; i >= 0; i--) {
            if (!func_00472E40(D_0021E6A4)) {
                if (func_00472E40(2)) {
                    func_004236A0(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, D_0021E6A8, D_0021E6AC, rate, 0.25f,
                                  *(f32 *)(vars + 0xA4), *(f32 *)(vars + 0xA8), D_0021E6B8);
                } else {
                    func_004236A0(moby, moby + 0x10, *(s16 *)(vars + 0xAE), 2, 3, vars, D_0021E6A8, D_0021E6AC, rate, 0.5f,
                                  *(f32 *)(vars + 0xA4) * 0.75f, *(f32 *)(vars + 0xA8), D_0021E6B8);
                }
            }
        }
        if (func_00453CE8(timer)) {
            func_00474368(moby, 4, -1);
        }
        break;
    }
    case 3:
        break;
    case 4:
        func_0046C6B0(moby);
        break;
    }
}
