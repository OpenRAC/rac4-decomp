/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

extern s32 D_00221770;
extern f32 D_003D1A40[];
extern f32 D_003D1A28[];
extern f32 D_003D19F8[];
extern f32 D_003D1A10[];
extern Point D_003D92C8[];
extern Point D_003D92F0[];
extern Point D_003D92A0[];

extern s32 func_004977E0(s32);
extern void func_005065D8(s32 arg0, s32 arg1);
extern s32 func_00506508(u32 id, s32 mask, s32 enabled);
extern s32 func_00430E80(u32 key);
extern s32 func_005058E0(u32 id, f32 a, f32 b);
extern s32 func_00504B90(u32 id, f32 amount);
extern s32 func_00505DD0(u32 id, s32 amount);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_005054F8(u32 id, s32 amount);
extern void *func_004A2A48(s32 arg0);
extern s32 func_00506120(u32 id, u32 value);
extern void func_00501638(s32 *a0, s32 a1, s32 a2);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_004A0870(u32 key);
extern s32 func_00504238(s32 handle, f32 a, f32 b);
extern s32 func_00504AA8(u32 id, f32 amount);
extern s32 func_00505040(u32 id, s32 enabled);
extern s32 func_005065F8(u32 id, s32 mask, s32 enabled);
extern s32 func_004A09E8(u32 key);
extern s32 func_00505410(u32 id, f32 amount);
extern s32 func_00505B70(s32 index, s32 handle);

/* Build the local player's HUD panel and its 64 list rows for the current layout. */
void func_004AD8E8__pal(void)
{
    s32 player = func_00505B20();
    s32 layout = func_004977E0(player);
    u32 color;
    s32 row;

    func_00506B70(0x70000);
    func_00506B70(0x70001);
    func_005065D8(0x70001, 1);
    func_00506508(0x70001, 8, 1);
    func_00506B70(0x70002);
    func_00506508(0x70002, 2, 1);

    func_00430E80(0x70003);
    func_005058E0(0x70003, D_003D1A40[layout], 0.25f);
    func_00504B90(0x70003, -0.785398f);
    func_00505DD0(0x70002, 0x70003);

    func_00430E80(0x70004);
    func_005058E0(0x70004, D_003D1A40[layout], 0.25f);
    func_00504B90(0x70004, 0.785398f);
    func_00505DD0(0x70002, 0x70004);

    func_00430E80(0x70005);
    func_005058E0(0x70005, D_003D1A40[layout], 0.25f);
    func_00504B90(0x70005, 0.785398f);
    func_00505DD0(0x70002, 0x70005);

    func_00430E80(0x70006);
    func_005058E0(0x70006, D_003D1A40[layout], 0.25f);
    func_00504B90(0x70006, -0.785398f);
    func_00505DD0(0x70002, 0x70006);
    func_00505DD0(0x70001, 0x70002);

    func_00430E80(0x70008);
    func_00505328(0x70008, 0x80808080);
    func_005054F8(0x70008, 1);
    func_00506120(0x70008, (u32)func_004A2A48(0));
    func_00505DD0(0x70001, 0x70008);
    func_00505DD0(0x70000, 0x70001);

    switch (layout) {
    case 0:
    case 2:
        func_00501638(&D_00221770, 3, -1);
        break;
    case 1:
    case 3:
        func_00501638(&D_00221770, 4, -1);
        break;
    case 4:
        func_00501638(&D_00221770, 5, -1);
        break;
    }
    color = func_004989C0(player, 0);
    func_00505328(func_004A1A60(&D_00221770, 3), color);
    func_00505328(func_004A1A60(&D_00221770, 2),
        ((u32)(s32)((color >> 24) * 0.1f) << 24) | (color & 0xFFFFFF));
    func_00505DD0(0x70000, D_00221770);
    func_00504F68(func_004A1A60(&D_00221770, 2), 0);

    func_00506B70(0x7000F);
    func_00430E80(0x7000E);
    func_005058E0(0x7000E, 0.04f, 0.0533332f);
    func_00505328(0x7000E, 0x80D0D0D0);
    func_005054F8(0x7000E, 0x757B);
    func_00505DD0(0x7000F, 0x7000E);
    for (row = 0; row < 64; row++) {
        func_00430E80(0x70010 + row * 8);
        func_00505DD0(0x7000F, 0x70010 + row * 8);
    }
    func_00505DD0(0x70000, 0x7000F);

    func_00430E80(0x70009);
    func_00504F68(0x70009, 0);
    func_005058E0(0x70009, 0.08f, 0.1066664f);
    func_005054F8(0x70009, 0x75BD);
    func_00505DD0(0x70000, 0x70009);

    func_00430E80(0x7000A);
    func_00504F68(0x7000A, 0);
    func_005058E0(0x7000A, 0.08f, 0.1066664f);
    func_005054F8(0x7000A, 0x75BE);
    func_00505DD0(0x70000, 0x7000A);

    func_004A0870(0x7000B);
    func_00504238(0x7000B, D_003D92C8[layout].x, D_003D92C8[layout].y);
    func_00504AA8(0x7000B, D_003D19F8[layout]);
    func_005058E0(0x7000B, D_003D1A28[layout], 1.0f);
    func_00505328(0x7000B, 0x80D0D0D0);
    func_00505040(0x7000B, 1);
    func_005065F8(0x7000B, 1, 1);
    func_00504F68(0x7000B, 0);
    func_00505DD0(0x70000, 0x7000B);

    func_004A0870(0x7000C);
    func_00504238(0x7000C, D_003D92F0[layout].x, D_003D92F0[layout].y);
    func_00504AA8(0x7000C, D_003D1A10[layout]);
    func_005058E0(0x7000C, D_003D1A28[layout], 1.0f);
    func_00505328(0x7000C, 0x80D0D0D0);
    func_00505040(0x7000C, 1);
    func_005065F8(0x7000C, 1, 1);
    func_00504F68(0x7000C, 0);
    func_00505DD0(0x70000, 0x7000C);

    func_004A09E8(0x70011);
    func_00504238(0x70011, D_003D92A0[layout].x, D_003D92A0[layout].y);
    func_005058E0(0x70011, D_003D19F8[layout], D_003D19F8[layout]);
    func_00505328(0x70011, 0x80D0D0D0);
    func_00505040(0x70011, 1);
    func_00505410(0x70011, 0.0f);
    func_00504E68(0x70011, 3, 3);
    func_00505DD0(0x70000, 0x70011);
    func_00505B70(7, 0x70000);
}
