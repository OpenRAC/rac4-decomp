/* Not matching yet: SIZE ours 1256 / disc 1252 (tools/try_func.py func_L01_00411B20 --diff). Not part of the build. */
#include "common.h"

extern s32 D_001D3F40[];
extern s32 D_0021DE6C;
extern s32 *D_0021DDA4;
extern s32 D_00222B10;
s32 D_00221018 = 0x41700000;
s32 D_0022101C = 0;
s32 D_00221020 = 0x43AF0000;

extern void func_0044D2B8(void *, s32, s32, s32);
extern u64 func_00448F98(s32, s32);
extern void func_L01_00411778(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s64, u64);
extern void func_0044A080(s32, s32, s32, s32, s32, s32, s32, s32, s64, u64);

/* Draws the turning frame round the screen, and the corner shades and the
 * backdrop in the first game mode. */
void func_L01_00411B20(u8 *moby) {
    s32 width = D_001D3F40[0];
    s32 height = D_001D3F40[1];
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 half_width;
    f32 half_height;
    f32 spread;
    f32 turn;
    f32 inset;
    s32 cx;
    s32 cy;
    s32 size;
    u64 tex;

    if (D_0021DE6C != 0) {
        D_00221018 = -1;
        D_0022101C = 0xEC;
        D_00221020 = 0xF0;
    }
    half_width = (f32)width * 0.5f;
    half_height = (f32)height * 0.5f;
    func_0044D2B8(&D_00222B10, 2, 2, 1);
    cx = half_width;
    cy = half_height;
    tex = func_00448F98(0x46, 1);
    spread = half_width - half_height;
    func_L01_00411778(cx, cy, (s32)spread, 0, cy, cy, 0, 0, 0.0f, 0x40, 0x40, (s32)0x80101055, tex);
    func_L01_00411778(cx, cy, cx, 0, cy, cy, 0, 0, 4.712389f, 0x40, 0x40, (s32)0x80101055, tex);
    func_L01_00411778(cx, cy, (s32)spread, cy, cy, cy, 0, 0, 1.5707964f, 0x40, 0x40, (s32)0x80101055, tex);
    func_L01_00411778(cx, cy, cx, cy, cy, cy, 0, 0, 3.1415927f, 0x40, 0x40, (s32)0x80101055, tex);
    tex = func_00448F98(0x44, 1);
    turn = *(f32 *)(vars + 0xC) * 1.5707964f * 0.8f;
    inset = half_height * 0.7f;
    size = inset;
    half_height -= inset;
    half_width -= inset;
    func_L01_00411778(cx, cy, (s32)half_width, (s32)half_height, size, size, 0, 0, turn + 0.0f, 0x40, 0x40, (s32)0x801080FF,
                      tex);
    func_L01_00411778(cx, cy, cx, (s32)half_height, size, size, 0, 0, turn + 4.712389f, 0x40, 0x40, (s32)0x801080FF, tex);
    func_L01_00411778(cx, cy, (s32)half_width, cy, size, size, 0, 0, turn + 1.5707964f, 0x40, 0x40, (s32)0x801080FF, tex);
    func_L01_00411778(cx, cy, cx, cy, size, size, 0, 0, turn + 3.1415927f, 0x40, 0x40, (s32)0x801080FF, tex);
    if (D_0021DDA4[0] == 1) {
        u64 shade;

        func_0044D2B8(&D_00222B10, 8, 1, 1);
        shade = func_00448F98(0x42, 1);
        func_0044A080(0, 0, cx, cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        func_0044A080(width, 0, -cx, cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        func_0044A080(0, height, cx, -cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        func_0044A080(width, height, -cx, -cy, 0, 0, 0xFF, 0xFF, 0x607F7F7F, shade);
        func_0044D2B8(&D_00222B10, 0xA, 1, 1);
        shade = func_00448F98(D_00221018, 1);
        func_0044A080(0, 0, width, height, 0xA, 8, D_0022101C, D_00221020, 0x7F7F7F7F, shade);
    }
}
