#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x78];
    s32 f7C;
    s32 f80;
    u8 pad84[0xDC];
    u8 f160;
    u8 pad161[0x13];
    s32 f174;
} Unk3096A8;

extern Unk3096A8 D_003096A8;
extern s32 D_00221748;
extern u8 D_001CE0D8[][8];

u8 D_0021F7C8 = 0;
s32 D_00221738 = 0;
union FloatBits {f32 value; u32 bits;}; union FloatBits D_0022173C = {0.0f};

extern s32 func_0046A350(void);
extern void *func_004A1A60(void *, s32);
extern void func_00504550(void *, f32 *, f32 *);
extern u8 *func_004FBF90(s32, s32);
extern s32 func_0045E038(s32);
extern s32 func_00505238(void *, s32);
extern void func_005058E0(void *, f32, f32);
extern void func_005054F8(void *, s32);
extern s32 func_00505328(void *, u32);
extern void func_00505410(void *, f32);
extern void func_00504238(void *, f32, f32);
extern void func_00499CE0(s32);
extern s32 func_00499CA0(void *, s32);
extern void func_00506120(void *, s32);
extern void func_00497980(s32);
extern f32 func_004757E0(f32 *, f32, f32, f32);
extern f32 func_004756D0(f32, f32, f32);

/* Runs the menu's item showcase: steps through the unlocked entries, sliding the panel in, enlarging its icon and sliding it out. */
void func_004B31D0(void) {
    s32 a0;
    f32 sp0;
    f32 sp4;
    u8 *s2;
    f32 f20;

    a0 = func_0046A350() & 0x6DF4;
    if (a0 == 0) {
        D_003096A8.f0 += 1;
        D_003096A8.f160 = 0;
        return;
    }

    while (((a0 >> D_003096A8.f80) ^ 1) & 1) {
        D_003096A8.f80 += 1;
        if (D_003096A8.f80 >= 0x10) {
            D_003096A8.f80 = 0;
            D_003096A8.f0 += 1;
            D_00221738 = 0;
            D_0021F7C8 = 0;
            return;
        }
    }

    func_00504550(func_004A1A60(&D_00221748, 0x2E), &sp0, &sp4);
    sp0 -= 0.5f;
    if (D_0021F7C8 == 0) {
        D_0021F7C8 = 1;
        s2 = func_004FBF90(6, D_003096A8.f80);
        func_00505238(func_004A1A60(&D_00221748, 0x3A), func_0045E038(*(s32 *)(s2 + 0x14)));
        func_005058E0(func_004A1A60(&D_00221748, 0x35), 0.11f, 0.11f * 1.33333f);
        func_005054F8(func_004A1A60(&D_00221748, 0x35), 0x7548);
        func_00505328(func_004A1A60(&D_00221748, 0x35), 0x80D0D0D0);
        func_00505410(func_004A1A60(&D_00221748, 0x35), 1.0f);
        sp0 = -0.75f;
        func_00504238(func_004A1A60(&D_00221748, 0x2E), -0.25f, sp4);
        func_00504238(func_004A1A60(&D_00221748, 0x36), 1.25f, sp4);
        if (D_003096A8.f174 != 0) {
            func_00499CE0(D_003096A8.f174);
        }
        D_003096A8.f174 = func_00499CA0(D_001CE0D8[*(s32 *)(s2 + 0x10)], -1);
        func_005054F8(func_004A1A60(&D_00221748, 0x34), 1);
        func_00506120(func_004A1A60(&D_00221748, 0x34), D_003096A8.f174);
    }

    switch (D_00221738) {
        case 0:
            func_00497980(0x2B);
            D_00221738 += 1;
            /* fallthrough */
        case 1:
            if (func_004757E0(&sp0, 0.0f, 0.0f, 0.05f) != 0.0f) {
                func_00504238(func_004A1A60(&D_00221748, 0x2E), sp0 + 0.5f, sp4);
                func_00504238(func_004A1A60(&D_00221748, 0x36), 0.5f - sp0, sp4);
                return;
            }
            func_00497980(0x36);
            D_003096A8.f7C = 0x3C;
            D_00221738 += 1;
            return;

        case 2:
            func_00497980(0x2C);
            func_005054F8(func_004A1A60(&D_00221748, 0x35), 0x7549);
            func_00505328(func_004A1A60(&D_00221748, 0x35), 0x80D0D0D0);
            D_00221738 += 1;
            /* fallthrough */
        case 3:
            if (func_004757E0(&D_0022173C.value, 1.0f, 0.0f, 0.05f) != 0.0f) {
                f20 = func_004756D0(0.11f, 0.3f, D_0022173C.value);
                func_005058E0(func_004A1A60(&D_00221748, 0x35), f20, f20 * 1.33333f);
                func_00505410(func_004A1A60(&D_00221748, 0x35), 1.0f - D_0022173C.value);
                return;
            }
            D_003096A8.f7C = 0x3C;
            D_00221738 += 1;
            return;

        case 4:
            func_00497980(0x2D);
            D_00221738 += 1;
            /* fallthrough */
        case 5:
            if (func_004757E0(&sp0, 0.75f, 0.0f, 0.05f) != 0.0f) {
                func_00504238(func_004A1A60(&D_00221748, 0x2E), sp0 + 0.5f, sp4);
                func_00504238(func_004A1A60(&D_00221748, 0x36), 0.5f - sp0, sp4);
                return;
            }
            D_0022173C.value = 0.0f;
            D_00221738 = 0;
            D_0021F7C8 = 0;
            D_003096A8.f80 += 1;
            return;
    }
}
