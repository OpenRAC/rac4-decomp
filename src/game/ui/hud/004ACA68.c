/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/game.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

extern s32 D_00221670;
extern f32 D_003D19D0[];
extern f32 D_003D19B8[];
extern f32 D_003D1988[];
extern f32 D_003D19A0[];
extern Point D_003D9250[];
extern Point D_003D9278[];
extern Point D_003D9228[];

extern s32 func_00496B88(s32);
extern void func_005065D8(s32 arg0, s32 arg1);
extern s32 gui_group_set_flag(u32 id, s32 mask, s32 enabled);
extern s32 func_00430E80(u32 key);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 func_00504B90(u32 id, f32 amount);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern void *image_unpacker_get(s32 arg0);
extern s32 func_00506120(u32 id, u32 value);
extern void func_00501638(s32 *a0, s32 a1, s32 a2);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 func_004A0870(u32 key);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 func_00504AA8(u32 id, f32 amount);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 func_005065F8(u32 id, s32 mask, s32 enabled);
extern s32 func_004A09E8(u32 key);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 func_00505B70(s32 index, s32 handle);

/* Build the local player's HUD panel and its 64 list rows for the current layout. */
void func_004ACA68(void)
{
    s32 player = gui_context_current();
    s32 layout = func_00496B88(player);
    u32 color;
    s32 row;

    func_00506B70(0x70000);
    func_00506B70(0x70001);
    func_005065D8(0x70001, 1);
    gui_group_set_flag(0x70001, 8, 1);
    func_00506B70(0x70002);
    gui_group_set_flag(0x70002, 2, 1);

    func_00430E80(0x70003);
    gui_element_set_size(0x70003, D_003D19D0[layout], 0.25f);
    func_00504B90(0x70003, -0.785398f);
    gui_group_append_element(0x70002, 0x70003);

    func_00430E80(0x70004);
    gui_element_set_size(0x70004, D_003D19D0[layout], 0.25f);
    func_00504B90(0x70004, 0.785398f);
    gui_group_append_element(0x70002, 0x70004);

    func_00430E80(0x70005);
    gui_element_set_size(0x70005, D_003D19D0[layout], 0.25f);
    func_00504B90(0x70005, 0.785398f);
    gui_group_append_element(0x70002, 0x70005);

    func_00430E80(0x70006);
    gui_element_set_size(0x70006, D_003D19D0[layout], 0.25f);
    func_00504B90(0x70006, -0.785398f);
    gui_group_append_element(0x70002, 0x70006);
    gui_group_append_element(0x70001, 0x70002);

    func_00430E80(0x70008);
    gui_element_set_color(0x70008, 0x80808080);
    gui_element_set_image_index(0x70008, 1);
    func_00506120(0x70008, (u32)image_unpacker_get(0));
    gui_group_append_element(0x70001, 0x70008);
    gui_group_append_element(0x70000, 0x70001);

    switch (layout) {
    case 0:
    case 2:
        func_00501638(&D_00221670, 3, -1);
        break;
    case 1:
    case 3:
        func_00501638(&D_00221670, 4, -1);
        break;
    case 4:
        func_00501638(&D_00221670, 5, -1);
        break;
    }
    color = func_004989C0(player, 0);
    gui_element_set_color(ui_id_offset(&D_00221670, 3), color);
    gui_element_set_color(ui_id_offset(&D_00221670, 2),
        ((u32)(s32)((color >> 24) * 0.1f) << 24) | (color & 0xFFFFFF));
    gui_group_append_element(0x70000, D_00221670);
    gui_element_set_visible(ui_id_offset(&D_00221670, 2), 0);

    func_00506B70(0x7000F);
    func_00430E80(0x7000E);
    gui_element_set_size(0x7000E, 0.04f, 0.0533332f);
    gui_element_set_color(0x7000E, 0x80D0D0D0);
    gui_element_set_image_index(0x7000E, 0x757B);
    gui_group_append_element(0x7000F, 0x7000E);
    for (row = 0; row < 64; row++) {
        func_00430E80(0x70010 + row * 8);
        gui_group_append_element(0x7000F, 0x70010 + row * 8);
    }
    gui_group_append_element(0x70000, 0x7000F);

    func_00430E80(0x70009);
    gui_element_set_visible(0x70009, 0);
    gui_element_set_size(0x70009, 0.08f, 0.1066664f);
    gui_element_set_image_index(0x70009, 0x75BD);
    gui_group_append_element(0x70000, 0x70009);

    func_00430E80(0x7000A);
    gui_element_set_visible(0x7000A, 0);
    gui_element_set_size(0x7000A, 0.08f, 0.1066664f);
    gui_element_set_image_index(0x7000A, 0x75BE);
    gui_group_append_element(0x70000, 0x7000A);

    func_004A0870(0x7000B);
    gui_element_set_position(0x7000B, D_003D9250[layout].x, D_003D9250[layout].y);
    func_00504AA8(0x7000B, D_003D1988[layout]);
    gui_element_set_size(0x7000B, D_003D19B8[layout], 1.0f);
    gui_element_set_color(0x7000B, 0x80D0D0D0);
    gui_element_set_shadow(0x7000B, 1);
    func_005065F8(0x7000B, 1, 1);
    gui_element_set_visible(0x7000B, 0);
    gui_group_append_element(0x70000, 0x7000B);

    func_004A0870(0x7000C);
    gui_element_set_position(0x7000C, D_003D9278[layout].x, D_003D9278[layout].y);
    func_00504AA8(0x7000C, D_003D19A0[layout]);
    gui_element_set_size(0x7000C, D_003D19B8[layout], 1.0f);
    gui_element_set_color(0x7000C, 0x80D0D0D0);
    gui_element_set_shadow(0x7000C, 1);
    func_005065F8(0x7000C, 1, 1);
    gui_element_set_visible(0x7000C, 0);
    gui_group_append_element(0x70000, 0x7000C);

    func_004A09E8(0x70011);
    gui_element_set_position(0x70011, D_003D9228[layout].x, D_003D9228[layout].y);
    gui_element_set_size(0x70011, D_003D1988[layout], D_003D1988[layout]);
    gui_element_set_color(0x70011, 0x80D0D0D0);
    gui_element_set_shadow(0x70011, 1);
    gui_element_set_alpha(0x70011, 0.0f);
    func_00504E68(0x70011, 3, 3);
    gui_group_append_element(0x70000, 0x70011);
    func_00505B70(7, 0x70000);
}
