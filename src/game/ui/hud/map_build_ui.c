/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

extern s32 map_frame_gui;
extern f32 map_mark_widths[];
extern f32 map_text_widths[];
extern f32 map_title_scales[];
extern f32 map_hint_text_scales[];
extern Point map_title_text_positions[];
extern Point map_hint_positions[];
extern Point D_003D9228[];

extern s32 ui_player_get_layout_forward(s32);
extern void gui_container_set_clip(s32 arg0, s32 arg1);
extern s32 gui_group_set_flag(u32 id, s32 mask, s32 enabled);
extern s32 gui_page_add_element(u32 key);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 gui_element_set_rotation(u32 id, f32 amount);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern void *image_unpacker_get(s32 arg0);
extern s32 gui_image_set_source(u32 id, u32 value);
extern void gui_layout_instantiate(s32 *a0, s32 a1, s32 a2);
extern u32 ui_player_get_color(s32 a0, s32 a1);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_page_add_text_box(u32 key);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_text_scale(u32 id, f32 amount);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_text_box_set_layout(u32 id, s32 mask, s32 enabled);
extern s32 gui_page_add_text(u32 key);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_set_page_root(s32 index, s32 handle);

/* Build the local player's HUD panel and its 64 list rows for the current layout. */
void map_build_ui(void)
{
    s32 player = gui_context_current();
    s32 layout = ui_player_get_layout_forward(player);
    u32 color;
    s32 row;

    gui_group_create(0x70000);
    gui_group_create(0x70001);
    gui_container_set_clip(0x70001, 1);
    gui_group_set_flag(0x70001, 8, 1);
    gui_group_create(0x70002);
    gui_group_set_flag(0x70002, 2, 1);

    gui_page_add_element(0x70003);
    gui_element_set_size(0x70003, map_mark_widths[layout], 0.25f);
    gui_element_set_rotation(0x70003, -0.785398f);
    gui_group_append_element(0x70002, 0x70003);

    gui_page_add_element(0x70004);
    gui_element_set_size(0x70004, map_mark_widths[layout], 0.25f);
    gui_element_set_rotation(0x70004, 0.785398f);
    gui_group_append_element(0x70002, 0x70004);

    gui_page_add_element(0x70005);
    gui_element_set_size(0x70005, map_mark_widths[layout], 0.25f);
    gui_element_set_rotation(0x70005, 0.785398f);
    gui_group_append_element(0x70002, 0x70005);

    gui_page_add_element(0x70006);
    gui_element_set_size(0x70006, map_mark_widths[layout], 0.25f);
    gui_element_set_rotation(0x70006, -0.785398f);
    gui_group_append_element(0x70002, 0x70006);
    gui_group_append_element(0x70001, 0x70002);

    gui_page_add_element(0x70008);
    gui_element_set_color(0x70008, 0x80808080);
    gui_element_set_image_index(0x70008, 1);
    gui_image_set_source(0x70008, (u32)image_unpacker_get(0));
    gui_group_append_element(0x70001, 0x70008);
    gui_group_append_element(0x70000, 0x70001);

    switch (layout) {
    case 0:
    case 2:
        gui_layout_instantiate(&map_frame_gui, 3, -1);
        break;
    case 1:
    case 3:
        gui_layout_instantiate(&map_frame_gui, 4, -1);
        break;
    case 4:
        gui_layout_instantiate(&map_frame_gui, 5, -1);
        break;
    }
    color = ui_player_get_color(player, 0);
    gui_element_set_color(ui_id_offset(&map_frame_gui, 3), color);
    gui_element_set_color(ui_id_offset(&map_frame_gui, 2),
        ((u32)(s32)((color >> 24) * 0.1f) << 24) | (color & 0xFFFFFF));
    gui_group_append_element(0x70000, map_frame_gui);
    gui_element_set_visible(ui_id_offset(&map_frame_gui, 2), 0);

    gui_group_create(0x7000F);
    gui_page_add_element(0x7000E);
    gui_element_set_size(0x7000E, 0.04f, 0.0533332f);
    gui_element_set_color(0x7000E, 0x80D0D0D0);
    gui_element_set_image_index(0x7000E, 0x757B);
    gui_group_append_element(0x7000F, 0x7000E);
    for (row = 0; row < 64; row++) {
        gui_page_add_element(0x70010 + row * 8);
        gui_group_append_element(0x7000F, 0x70010 + row * 8);
    }
    gui_group_append_element(0x70000, 0x7000F);

    gui_page_add_element(0x70009);
    gui_element_set_visible(0x70009, 0);
    gui_element_set_size(0x70009, 0.08f, 0.1066664f);
    gui_element_set_image_index(0x70009, 0x75BD);
    gui_group_append_element(0x70000, 0x70009);

    gui_page_add_element(0x7000A);
    gui_element_set_visible(0x7000A, 0);
    gui_element_set_size(0x7000A, 0.08f, 0.1066664f);
    gui_element_set_image_index(0x7000A, 0x75BE);
    gui_group_append_element(0x70000, 0x7000A);

    gui_page_add_text_box(0x7000B);
    gui_element_set_position(0x7000B, map_title_text_positions[layout].x, map_title_text_positions[layout].y);
    gui_element_set_text_scale(0x7000B, map_title_scales[layout]);
    gui_element_set_size(0x7000B, map_text_widths[layout], 1.0f);
    gui_element_set_color(0x7000B, 0x80D0D0D0);
    gui_element_set_shadow(0x7000B, 1);
    gui_text_box_set_layout(0x7000B, 1, 1);
    gui_element_set_visible(0x7000B, 0);
    gui_group_append_element(0x70000, 0x7000B);

    gui_page_add_text_box(0x7000C);
    gui_element_set_position(0x7000C, map_hint_positions[layout].x, map_hint_positions[layout].y);
    gui_element_set_text_scale(0x7000C, map_hint_text_scales[layout]);
    gui_element_set_size(0x7000C, map_text_widths[layout], 1.0f);
    gui_element_set_color(0x7000C, 0x80D0D0D0);
    gui_element_set_shadow(0x7000C, 1);
    gui_text_box_set_layout(0x7000C, 1, 1);
    gui_element_set_visible(0x7000C, 0);
    gui_group_append_element(0x70000, 0x7000C);

    gui_page_add_text(0x70011);
    gui_element_set_position(0x70011, D_003D9228[layout].x, D_003D9228[layout].y);
    gui_element_set_size(0x70011, map_title_scales[layout], map_title_scales[layout]);
    gui_element_set_color(0x70011, 0x80D0D0D0);
    gui_element_set_shadow(0x70011, 1);
    gui_element_set_alpha(0x70011, 0.0f);
    gui_element_set_alignment_by_id(0x70011, 3, 3);
    gui_group_append_element(0x70000, 0x70011);
    gui_set_page_root(7, 0x70000);
}
