#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

extern s32 draw_camera;
extern u8 *moby_array_end;
extern u8 *level_cuboids;

extern void func_L01_0055B9C8(void *, u8 *, u8 *, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_L01_0055B2B0(void *, u8 *, s32, s32, s32);
extern void ribbon_group_set_point_position(void *, u8 *, s32, u8 *);
extern void ribbon_group_set_style(void *, u8 *, s32, s32);
extern void func_L01_0055B718(void *, u8 *, s32);
extern void func_00474368(u8 *, s32, s32);

s32 func_L01_004340D0(u8 *moby, u8 *p, s32 arg2) {
    u8 *q = p + 0x40;
    s32 a;
    s32 b;

    *(s32 *)(p + 0xF0) = p[8];
    *(s32 *)(p + 0xF4) = p[9];
    *(s32 *)(p + 0xF8) = p[0xA];
    *(s32 *)(p + 0xFC) = p[0xB];
    func_L01_0055B9C8(&draw_camera, q, p + 0x100, p[4]);
    a = *(s32 *)(p + 0x1C);
    b = func_00454480(a, 0, 0.25f);
    func_L01_0055B2B0(&draw_camera, q, 0, b, a);
    func_L01_0055B2B0(&draw_camera, q, 1, b, a);
    if (moby < moby_array_end) {
        *(s16 *)p = (*(s16 *)p * 5 + 2) / 6;
        ribbon_group_set_point_position(&draw_camera, q, 0, moby + 0x10);
        if (*(s32 *)(p + 0xC) != -1) {
            ribbon_group_set_point_position(&draw_camera, q, 1, level_cuboids + *(s32 *)(p + 0xC) * 128 + 0x30);
        }
    }
    *(s32 *)(p + 0x10) = arg2;
    if (arg2 != 0) {
        ribbon_group_set_style(&draw_camera, p + 0x40, arg2, 1);
    }
    if (p[5] != 0) {
        moby[0xBE] |= 4;
        func_00474368(moby, 1, -1);
    } else {
        func_L01_0055B718(&draw_camera, p + 0x40, 1);
        moby[0xBE] &= ~4;
        func_00474368(moby, 2, -1);
    }
    return 1;
}
