/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 flags;
    u8 pad4[0xC];
    char label[96];
    char text[32];
    char left[32];
    char right[32];
    f32 x;
    f32 y;
    f32 timer;
    s32 active;
    u8 padE0[0xC];
} State;

typedef struct {
    f32 x, y;
} Position;

extern State hud_popups[];
extern u8 game_settings[];
extern s32 is_online_game, D_0021EE58;
extern Position D_003D16F0[], hud_popup_three_line_positions[], hud_popup_message_positions[], hud_popup_second_message_positions[];
extern f32 hud_popup_message_text_scales[], hud_popup_widths[], hud_popup_meter_text_scales[], hud_popup_meter_widths[];
extern s32 gui_context_current(void);
extern s32 ui_player_get_layout_forward(s32);
extern u32 ui_player_get_color(s32, s32);
extern s32 gui_context_select_pal(u32);
extern s32 gui_page_add_text_ntsc(u32);
extern s32 gui_element_set_position_ntsc(s32, f32, f32);
extern s32 gui_element_set_size_ntsc(u32, f32, f32);
extern s32 gui_element_apply_anim_frame(u32, s32);
extern s32 gui_element_set_alignment_by_id(s32, s32, s32);
extern s32 gui_element_set_visible_ntsc(u32, s32);
extern s32 gui_group_append_element_ntsc(u32, s32);
extern s32 gui_element_set_text(s32, const char *);
extern s32 gui_page_add_element_ntsc(u32);
extern s32 gui_element_set_corner_colors_ntsc(s32, s32, s32, s32, s32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 gui_page_add_frame_ntsc(u32);
extern s32 gui_element_set_color_ntsc(s32, u32);
extern s32 gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_page_add_text_box_ntsc(u32);
extern s32 gui_element_set_text_scale_ntsc(u32, f32);
extern s32 gui_text_box_set_layout(u32, s32, s32);
extern s32 gui_text_box_set_option(u32, s32, s32);
extern s32 gui_set_page_root_ntsc(s32, s32);

/* Builds the current player's popup widgets (message box, timer lines, side labels and prompt)
   under UI group 0xE, positioned for the screen layout. */
void hud_popup_build_ui(void)
{
    s32 player = gui_context_current();
    s32 layout = ui_player_get_layout_forward(player);
    State *state = &hud_popups[player];
    u32 a, b, c;
    f32 x, y, base;

    a = ((u32)(s32)((ui_player_get_color(player, 3) >> 24) * 0.5f) << 24) | (ui_player_get_color(player, 3) & 0xFFFFFF);
    b = ((u32)(s32)((ui_player_get_color(player, 0) >> 24) * 0.5f) << 24) | (ui_player_get_color(player, 0) & 0xFFFFFF);
    c = ((u32)(s32)((ui_player_get_color(player, 2) >> 24) * 0.5f) << 24) | (ui_player_get_color(player, 2) & 0xFFFFFF);
    state->x = 0.0f;
    state->y = 0.0f;
    state->timer = 0.0f;
    state->active = 0;
    gui_context_select_pal(0xE0000);

    gui_page_add_text_ntsc(0xE0007);
    gui_element_set_position_ntsc(0xE0007, D_003D16F0[layout].x, D_003D16F0[layout].y);
    gui_element_set_size_ntsc(0xE0007, 0.8f, 0.8f);
    gui_element_apply_anim_frame(0xE0007, 1);
    gui_element_set_alignment_by_id(0xE0007, 3, 3);
    gui_element_set_visible_ntsc(0xE0007, 0);
    gui_group_append_element_ntsc(0xE0000, 0xE0007);

    gui_page_add_text_ntsc(0xE0008);
    gui_element_set_position_ntsc(0xE0008, D_003D16F0[layout].x, D_003D16F0[layout].y + 0.04f);
    gui_element_set_size_ntsc(0xE0008, 1.2f, 1.2f);
    gui_element_apply_anim_frame(0xE0008, 1);
    gui_element_set_alignment_by_id(0xE0008, 3, 3);
    gui_element_set_visible_ntsc(0xE0008, 0);
    gui_element_set_text(0xE0008, hud_popups[player].text);
    gui_group_append_element_ntsc(0xE0000, 0xE0008);

    gui_page_add_text_ntsc(0xE0009);
    gui_element_set_position_ntsc(0xE0009, hud_popup_three_line_positions[layout].x, hud_popup_three_line_positions[layout].y);
    gui_element_set_size_ntsc(0xE0009, 0.8f, 0.8f);
    gui_element_apply_anim_frame(0xE0009, 1);
    gui_element_set_alignment_by_id(0xE0009, 2, 3);
    gui_element_set_visible_ntsc(0xE0009, 0);
    gui_group_append_element_ntsc(0xE0000, 0xE0009);

    gui_page_add_text_ntsc(0xE000B);
    x = hud_popup_three_line_positions[layout].x;
    y = hud_popup_three_line_positions[layout].y + 0.04f;
    gui_element_set_position_ntsc(0xE000B, x + 0.1f, y);
    gui_element_set_size_ntsc(0xE000B, 1.2f, 1.2f);
    gui_element_apply_anim_frame(0xE000B, 1);
    gui_element_set_alignment_by_id(0xE000B, 2, 3);
    gui_element_set_visible_ntsc(0xE000B, 0);
    gui_element_set_text(0xE000B, hud_popups[player].right);
    gui_group_append_element_ntsc(0xE0000, 0xE000B);

    gui_page_add_text_ntsc(0xE000A);
    gui_element_set_position_ntsc(0xE000A, x, y);
    gui_element_set_size_ntsc(0xE000A, 1.2f, 1.2f);
    gui_element_apply_anim_frame(0xE000A, 1);
    gui_element_set_alignment_by_id(0xE000A, 3, 3);
    gui_element_set_visible_ntsc(0xE000A, 0);
    gui_element_set_text(0xE000A, hud_popups[player].left);
    gui_group_append_element_ntsc(0xE0000, 0xE000A);

    gui_page_add_element_ntsc(0xE0002);
    base = hud_popup_message_positions[layout].y;
    gui_element_set_position_ntsc(0xE0002, hud_popup_message_positions[layout].x, base + 0.0f);
    gui_element_set_corner_colors_ntsc(0xE0002, a, b, b, c);
    gui_element_set_alpha(0xE0002, 0.0f);
    gui_group_append_element_ntsc(0xE0000, 0xE0002);
    gui_page_add_frame_ntsc(0xE0003);
    gui_element_set_position_ntsc(0xE0003, hud_popup_message_positions[layout].x, base + 0.0f);
    gui_element_set_color_ntsc(0xE0003, 0x80969696);
    gui_element_set_shadow_offset(0xE0003, 0.00390625f, 0.0052083205f);
    gui_element_set_alpha(0xE0003, 0.0f);
    gui_group_append_element_ntsc(0xE0000, 0xE0003);
    gui_page_add_text_box_ntsc(0xE0001);
    gui_element_set_position_ntsc(0xE0001, hud_popup_message_positions[layout].x, base);
    gui_element_set_text_scale_ntsc(0xE0001, hud_popup_message_text_scales[layout]);
    gui_element_set_size_ntsc(0xE0001, hud_popup_widths[layout], 1.0f);
    gui_element_set_color_ntsc(0xE0001, 0x80D0D0D0);
    gui_element_apply_anim_frame(0xE0001, 1);
    gui_text_box_set_layout(0xE0001, 1, 1);
    gui_element_set_alpha(0xE0001, 0.0f);
    gui_text_box_set_option(0xE0001, 0x1000, game_settings[0xBD] != 3);
    gui_group_append_element_ntsc(0xE0000, 0xE0001);

    gui_page_add_element_ntsc(0xE0005);
    base = hud_popup_second_message_positions[layout].y;
    gui_element_set_position_ntsc(0xE0005, hud_popup_second_message_positions[layout].x, base + 0.0f);
    gui_element_set_corner_colors_ntsc(0xE0005, a, b, b, c);
    gui_element_set_alpha(0xE0005, 0.0f);
    gui_group_append_element_ntsc(0xE0000, 0xE0005);
    gui_page_add_frame_ntsc(0xE0006);
    gui_element_set_position_ntsc(0xE0006, hud_popup_second_message_positions[layout].x, base + 0.0f);
    gui_element_set_color_ntsc(0xE0006, 0x80969696);
    gui_element_set_shadow_offset(0xE0006, 0.00390625f, 0.0052083205f);
    gui_element_set_alpha(0xE0006, 0.0f);
    gui_group_append_element_ntsc(0xE0000, 0xE0006);
    gui_page_add_text_box_ntsc(0xE0004);
    gui_element_set_position_ntsc(0xE0004, hud_popup_second_message_positions[layout].x, base);
    gui_element_set_text_scale_ntsc(0xE0004, hud_popup_message_text_scales[layout]);
    gui_element_set_size_ntsc(0xE0004, hud_popup_widths[layout], 1.0f);
    gui_element_set_color_ntsc(0xE0004, 0x80D0D0D0);
    gui_element_set_text(0xE0004, hud_popups[player].label);
    gui_element_apply_anim_frame(0xE0004, 1);
    gui_text_box_set_layout(0xE0004, 1, 1);
    gui_element_set_alpha(0xE0004, 0.0f);
    gui_text_box_set_option(0xE0004, 0x1000, game_settings[0xBD] != 3);
    gui_group_append_element_ntsc(0xE0000, 0xE0004);
    if (is_online_game == 1) {
        f32 bottom;
        gui_page_add_text_box_ntsc(0xE000C);
        gui_element_apply_anim_frame(0xE000C, 1);
        gui_element_set_color_ntsc(0xE000C, 0x80D0D0D0);
        gui_element_set_alpha(0xE000C, 0.0f);
        gui_text_box_set_layout(0xE000C, 1, 1);
        gui_text_box_set_option(0xE000C, 0x1000, 1);
        bottom = 0.9f;
        if (!is_online_game && D_0021EE58 == 1)
            bottom -= 0.5f;
        gui_element_set_position_ntsc(0xE000C, 0.5f, bottom);
        gui_element_set_text_scale_ntsc(0xE000C, hud_popup_meter_text_scales[layout]);
        gui_element_set_size_ntsc(0xE000C, hud_popup_meter_widths[layout], 1.0f);
        gui_group_append_element_ntsc(0xE0000, 0xE000C);
    }
    gui_set_page_root_ntsc(22, 0xE0000);
}
