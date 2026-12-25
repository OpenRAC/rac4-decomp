/* cflags: -O2 -G8 */
#include "common.h"

#include "ui_object.h"
#include "names/game.h"

extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_group_set_flag(u32, s32, s32);
extern s32 func_00430E80(u32);
extern s32 gui_element_set_size(u32, f32, f32);
extern s32 func_00504B90(u32, f32);
extern s32 gui_group_append_element(u32, s32);
extern u32 func_00498918(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_004A09E8(u32);

/* Creates all GUI elements of a list widget (root, header, decorations and eight rows) under
   parent. */
s32 func_004A0220(s32 parent, s32 context)
{
    s32 i, j;

    func_00506B70(((u32)context << 6) + 0x140002);
    gui_element_set_visible(((u32)context << 6) + 0x140002, 0);
    func_00506B70(((u32)context << 6) + 0x140006);
    gui_group_set_flag(((u32)context << 6) + 0x140006, 8, 1);
    func_00506B70(((u32)context << 6) + 0x140007);
    gui_group_set_flag(((u32)context << 6) + 0x140007, 2, 1);
    func_00430E80(((u32)context << 6) + 0x140008);
    gui_element_set_size(((u32)context << 6) + 0x140008, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)context << 6) + 0x140008, -0.785398f);
    gui_group_append_element(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x140008);
    func_00430E80(((u32)context << 6) + 0x140009);
    gui_element_set_size(((u32)context << 6) + 0x140009, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)context << 6) + 0x140009, 0.785398f);
    gui_group_append_element(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x140009);
    func_00430E80(((u32)context << 6) + 0x14000A);
    gui_element_set_size(((u32)context << 6) + 0x14000A, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)context << 6) + 0x14000A, 0.785398f);
    gui_group_append_element(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x14000A);
    func_00430E80(((u32)context << 6) + 0x14000B);
    gui_element_set_size(((u32)context << 6) + 0x14000B, 0.015f, 0.015f * 5.0f);
    func_00504B90(((u32)context << 6) + 0x14000B, -0.785398f);
    gui_group_append_element(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x14000B);
    gui_group_append_element(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140007);
    func_00430E80(((u32)context << 6) + 0x140004);
    gui_group_append_element(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140004);
    func_00430E80(((u32)context << 6) + 0x140005);
    gui_element_set_color(((u32)context << 6) + 0x140005, func_00498918(1, 0));
    gui_group_append_element(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140005);
    gui_group_append_element(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x140006);

    for (i = 0; i < 8; i++) {
        func_00430E80(((u32)context << 6) + 0x14000D + i * 2);
        gui_element_set_shadow(((u32)context << 6) + 0x14000D + i * 2, 1);
        gui_element_set_color(((u32)context << 6) + 0x14000D + i * 2, 0x40202020);
        gui_group_append_element(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000D + i * 2);
    }
    func_00430E80(((u32)context << 6) + 0x140003);
    gui_element_set_visible(((u32)context << 6) + 0x140003, 0);
    gui_group_append_element(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x140003);
    for (j = 0; j < 8; j++) {
        func_004A09E8(((u32)context << 6) + 0x14000E + j * 2);
        gui_element_set_shadow(((u32)context << 6) + 0x14000E + j * 2, 1);
        func_00504E68(((u32)context << 6) + 0x14000E + j * 2, 3, 3);
        gui_group_append_element(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000E + j * 2);
    }
    func_004A09E8(((u32)context << 6) + 0x14000C);
    gui_element_set_shadow(((u32)context << 6) + 0x14000C, 1);
    func_00504E68(((u32)context << 6) + 0x14000C, 3, 3);
    gui_element_set_color(((u32)context << 6) + 0x14000C, 0x80D0D0D0);
    gui_group_append_element(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000C);
    return gui_group_append_element(parent, ((u32)context << 6) + 0x140002);
}
