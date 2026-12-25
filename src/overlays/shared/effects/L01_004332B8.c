/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_005BBB48(void *a, u8 *p, s32 idx, s32 w);
extern void func_L00_005BBB90(void *a, u8 *p, s32 n, s32 flag);
extern void func_L01_00558718(s32 a0, char *p, s32 idx, s32 w1, s32 w2);
extern void func_L01_00558B80(void *context, u8 *state, s32 propagate);
extern void func_L01_00558E30(s32 arg0, u8 *list, s32 start, s32 count);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_222B28;
extern u32 D_222D2C;
extern s32 level_cuboids_short;

/* Sets up the ribbon of a ribbon moby from its data: colors, end points (the moby and probably a
   cuboid), style, and whether it starts extended. Returns 1. */
s32 func_L01_004332B8(u8 *moby, u8 *vars, s32 style)
{
    u8 *ribbon;
    s32 color;
    u32 dim_color;
    s32 end_cuboid;

    ribbon = vars + 0x40;
    *(s32 *)(vars + 0xF0) = vars[8];
    *(s32 *)(vars + 0xF4) = vars[9];
    *(s32 *)(vars + 0xF8) = vars[10];
    *(s32 *)(vars + 0xFC) = vars[11];
    func_L01_00558E30((s32)&D_222B28, ribbon, (s32)(vars + 0x100), vars[4]);
    color = *(s32 *)(vars + 0x1C);
    dim_color = func_L00_005BD140(color, 0, 0.25f);
    func_L01_00558718((s32)&D_222B28, (char *)ribbon, 0, dim_color, color);
    func_L01_00558718((s32)&D_222B28, (char *)ribbon, 1, dim_color, color);
    if ((u32)moby < D_222D2C) {
        func_L00_005BBB48(&D_222B28, ribbon, 0, (s32)(moby + 0x10));
        end_cuboid = *(s32 *)(vars + 0xC);
        if (end_cuboid != -1) {
            func_L00_005BBB48(&D_222B28, ribbon, 1, level_cuboids_short + (end_cuboid << 7) + 0x30);
        }
    }
    *(s32 *)(vars + 0x10) = style;
    if (style != 0) {
        func_L00_005BBB90(&D_222B28, vars + 0x40, style, 1);
    }
    if (vars[5] != 0) {
        moby[0xBE] = (u8)(moby[0xBE] | 4);
        func_L01_00591BD8(moby, 1, -1);
    } else {
        func_L01_00558B80(&D_222B28, vars + 0x40, 1);
        moby[0xBE] = (u8)(moby[0xBE] & 0xFB);
        func_L01_00591BD8(moby, 2, -1);
    }
    return 1;
}
