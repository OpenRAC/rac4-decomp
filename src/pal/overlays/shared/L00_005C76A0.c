#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_L00_0023EBA0[];
extern u8 D_00171E75[];
extern s32 D_L00_004B18F8[];
extern s32 D_L00_0022228C;

extern void func_004492A8(s32);
extern void func_004E88B8(s32, u64, s32);
extern s32 func_0045EB08(s32);
extern void screen_texture_draw(s32, s32, s32, s32, s32, s32);
extern s64 func_0045F440(s32);
/* EABI passes the four coordinates and angle in the floating-point registers. */
extern void gfx_draw_rotated_sprite(f32, f32, f32, f32, s32, s32, u64, f32);
extern void func_004493D8(void);

void func_L00_005C76A0(void)
{
    func_004492A8(0);
    func_004E88B8(0x42, 0x8000000044ULL, 0);
    func_004E88B8(0x47, 0x5360B, 0);
    if (D_L00_0023EBA0[0] == 2) {
        s32 y = D_L00_004B18F8[D_00171E75[0]];
        f32 size = 272.0f;
        f32 angle;
        f32 center;

        func_004E88B8(0x47, 0x2004B, 0);
        screen_texture_draw(func_0045EB08(30001), 223, y, 64, 64, 128);
        angle = (f32)(D_L00_0022228C % 55) * -6.2831854820251465f / 55.0f;
        center = (f32)((y + 32) << 4);
        gfx_draw_rotated_sprite(4080.0f, center, size, size, 64, 64, func_0045F440(func_0045EB08(30002)), angle);
    }
    func_004493D8();
}
