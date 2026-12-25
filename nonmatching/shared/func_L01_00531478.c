/* Not matching yet: SIZE ours 1624 / disc 1628 (tools/try_func.py func_L01_00531478 --diff). Not part of the build. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x70];
    s32 weapon;
    s32 timer;
    u8 pad78[0x178];
    Moby *first;
    Moby *second;
} Hero;

extern Hero D_0023F600;
extern s32 D_00222B20[2];
extern s32 D_002239D0[2];
extern u8 D_00222A9C[4];
extern f32 D_00222A60;
extern s32 D_0021DDB8;
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern vu0_q func_0047DED8(Moby *, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void func_0044EC80(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_L01_00531210(Moby *);
extern void func_L01_00530638(Moby *);
extern void func_L01_005309E8(Moby *);
extern void func_L01_00530790(Moby *);
extern void func_L01_005312D0(Moby *);
extern void func_L01_00530B10(Moby *);

/* Runs the weapon's two hand effects: sparks while it winds up, a glow that fades, its trail and the draw callbacks. */
void func_L01_00531478(void) {
    Moby *first = D_0023F600.first;
    Moby *second = D_0023F600.second;
    s32 i;

    if ((u32)(D_0023F600.timer - 0x4C) < 0x18) {
        for (i = 0; i < 2; i++) {
            vu0_q from = func_0047DED8(second, -1);
            f32 speed = func_004725D8(2.0f, 5.0f);
            f32 yaw = func_00472690();
            vu0_q to = func_004FE850(D_002239D0, speed, yaw, func_00472690());

            if (D_0023F600.weapon == 0x16) {
                func_0044E100(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, 0xFF204020);
            }
            if (D_0023F600.weapon == 0x17) {
                func_0044E100(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, -0x7FC0);
            }
            if (D_0023F600.weapon == 0x18) {
                func_0044E100(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, 0xFF20AAFF);
            }
            if (D_0023F600.weapon == 0x19) {
                func_0044E100(D_00222B20, &from, &to, 0xF, 2, 0, NULL, 0, 0, -1);
            }
        }
        if (D_0023F600.timer == 0x50) {
            func_L01_00531210(second);
            D_00222A60 = 0.6f;
        }
        if (D_00222A60 > 0.0f) {
            D_00222A60 -= 0.03f;
            if (D_00222A60 < 0.0f) {
                D_00222A60 = 0.0f;
            }
        }
        if (!(D_0021DDB8 & 7)) {
            func_L01_00530638(second);
        }
        if (D_0023F600.weapon == 0x16) {
            func_0044EC80(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF204020, 1);
            func_0044EC80(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF204020, 1);
        }
        if (D_0023F600.weapon == 0x17) {
            func_0044EC80(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, -0x7FC0, 1);
            func_0044EC80(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, -0x7FC0, 1);
        }
        if (D_0023F600.weapon == 0x18) {
            func_0044EC80(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF20AAFF, 1);
            func_0044EC80(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, 0xFF20AAFF, 1);
        }
        if (D_0023F600.weapon == 0x19) {
            func_0044EC80(D_00222B20, first, vu0_zero_r(), 0xFFFF, 2.0f, -1, 1);
            func_0044EC80(D_00222B20, second, vu0_zero_r(), 0xFFFF, 2.0f, -1, 1);
        }
    }
    if (D_0023F600.timer > 0x64) {
        if (D_0023F600.weapon == 0x16) {
            vu0_q none = vu0_zero_q();
            f32 t = (f32)(D_0023F600.timer - 0x64) / 100.0f;
            f32 fade = 1.0f - t;
            s32 color = func_00453C68(0xFF204020, 0x204020, t);
            func_0044EC80(D_00222B20, second, none, 0xFFFF, fade, color, 1);
        }
        if (D_0023F600.weapon == 0x17) {
            vu0_q none = vu0_zero_q();
            f32 t = (f32)(D_0023F600.timer - 0x64) / 100.0f;
            f32 fade = 1.0f - t;
            s32 color = func_00453C68(-0x7FC0, 0xFF8040, t);
            func_0044EC80(D_00222B20, second, none, 0xFFFF, fade, color, 1);
        }
        if (D_0023F600.weapon == 0x18) {
            vu0_q none = vu0_zero_q();
            f32 t = (f32)(D_0023F600.timer - 0x64) / 100.0f;
            f32 fade = 1.0f - t;
            s32 color = func_00453C68(0xFF20AAFF, 0x20AAFF, t);
            func_0044EC80(D_00222B20, second, none, 0xFFFF, fade, color, 1);
        }
        if (D_0023F600.weapon == 0x19) {
            vu0_q none = vu0_zero_q();
            f32 t = (f32)(D_0023F600.timer - 0x64) / 100.0f;
            f32 fade = 1.0f - t;
            s32 color = func_00453C68(-1, 0xFFFFFF, t);
            func_0044EC80(D_00222B20, second, none, 0xFFFF, fade, color, 1);
        }
    }
    if (D_0023F600.timer > 0x50) {
        func_004493E8(D_00222A9C, func_L01_005312D0, second);
    }
    func_L01_005309E8(second);
    func_L01_00530790(second);
    func_004493E8(D_00222A9C, func_L01_00530B10, second);
}
