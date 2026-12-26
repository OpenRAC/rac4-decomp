/* cflags: -O2 -G8 */
#include "common.h"

#include "ui_object.h"
#include "names/pal/game.h"

extern s32 gui_element_set_visible_ntsc(u32, s32);
extern s32 gui_group_set_flag_ntsc(u32, s32, s32);
extern s32 gui_page_add_element_ntsc(u32);
extern s32 gui_element_set_size_ntsc(u32, f32, f32);
extern s32 gui_element_set_rotation(u32, f32);
extern s32 gui_group_append_element_ntsc(u32, s32);
extern u32 ui_palette_get_color(s32, s32);
extern s32 gui_element_set_color_ntsc(s32, u32);
extern s32 gui_element_apply_anim_frame(u32, s32);
extern s32 gui_page_add_text_ntsc(u32);

/* Creates all GUI elements of a list widget (root, header, decorations and eight rows) under
   parent. */
s32 ui_list_create(s32 parent, s32 context)
{
    s32 i, j;

    gui_context_select_pal(((u32)context << 6) + 0x140002);
    gui_element_set_visible_ntsc(((u32)context << 6) + 0x140002, 0);
    gui_context_select_pal(((u32)context << 6) + 0x140006);
    gui_group_set_flag_ntsc(((u32)context << 6) + 0x140006, 8, 1);
    gui_context_select_pal(((u32)context << 6) + 0x140007);
    gui_group_set_flag_ntsc(((u32)context << 6) + 0x140007, 2, 1);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x140008);
    gui_element_set_size_ntsc(((u32)context << 6) + 0x140008, 0.015f, 0.015f * 5.0f);
    gui_element_set_rotation(((u32)context << 6) + 0x140008, -0.785398f);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x140008);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x140009);
    gui_element_set_size_ntsc(((u32)context << 6) + 0x140009, 0.015f, 0.015f * 5.0f);
    gui_element_set_rotation(((u32)context << 6) + 0x140009, 0.785398f);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x140009);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x14000A);
    gui_element_set_size_ntsc(((u32)context << 6) + 0x14000A, 0.015f, 0.015f * 5.0f);
    gui_element_set_rotation(((u32)context << 6) + 0x14000A, 0.785398f);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x14000A);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x14000B);
    gui_element_set_size_ntsc(((u32)context << 6) + 0x14000B, 0.015f, 0.015f * 5.0f);
    gui_element_set_rotation(((u32)context << 6) + 0x14000B, -0.785398f);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140007, ((u32)context << 6) + 0x14000B);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140007);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x140004);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140004);
    gui_page_add_element_ntsc(((u32)context << 6) + 0x140005);
    gui_element_set_color_ntsc(((u32)context << 6) + 0x140005, ui_palette_get_color(1, 0));
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140006, ((u32)context << 6) + 0x140005);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x140006);

    for (i = 0; i < 8; i++) {
        gui_page_add_element_ntsc(((u32)context << 6) + 0x14000D + i * 2);
        gui_element_apply_anim_frame(((u32)context << 6) + 0x14000D + i * 2, 1);
        gui_element_set_color_ntsc(((u32)context << 6) + 0x14000D + i * 2, 0x40202020);
        gui_group_append_element_ntsc(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000D + i * 2);
    }
    gui_page_add_element_ntsc(((u32)context << 6) + 0x140003);
    gui_element_set_visible_ntsc(((u32)context << 6) + 0x140003, 0);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x140003);
    for (j = 0; j < 8; j++) {
        gui_page_add_text_ntsc(((u32)context << 6) + 0x14000E + j * 2);
        gui_element_apply_anim_frame(((u32)context << 6) + 0x14000E + j * 2, 1);
        gui_element_set_alignment_by_id(((u32)context << 6) + 0x14000E + j * 2, 3, 3);
        gui_group_append_element_ntsc(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000E + j * 2);
    }
    gui_page_add_text_ntsc(((u32)context << 6) + 0x14000C);
    gui_element_apply_anim_frame(((u32)context << 6) + 0x14000C, 1);
    gui_element_set_alignment_by_id(((u32)context << 6) + 0x14000C, 3, 3);
    gui_element_set_color_ntsc(((u32)context << 6) + 0x14000C, 0x80D0D0D0);
    gui_group_append_element_ntsc(((u32)context << 6) + 0x140002, ((u32)context << 6) + 0x14000C);
    return gui_group_append_element_ntsc(parent, ((u32)context << 6) + 0x140002);
}
