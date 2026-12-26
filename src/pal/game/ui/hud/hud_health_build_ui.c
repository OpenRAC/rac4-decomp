/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x14];
    f32 value;
    u8 pad18[0x18];
    char label[0x14];
    s32 dirty;
    s32 timer;
    u8 pad4C[4];
} Bar;

extern Bar hud_health[];
extern s32 health_hud_widgets;
extern s32 hud_health_gui;
extern s32 is_online_game;

extern s32 ui_player_get_layout_ntsc(u32);
extern void gui_layout_instantiate_ntsc(s32 *, s32, s32);
extern s32 gui_element_set_text_ntsc(s32, u32);
extern s32 gui_group_set_flag_ntsc(u32, s32, s32);
extern u32 ui_player_get_color(s32, s32);
extern s32 gui_element_set_corner_colors_ntsc(s32, s32, s32, s32, s32);
extern s32 gui_element_get_rect_ntsc(u32, f32 *, f32 *, f32 *, f32 *);
extern s32 gui_element_set_rect_corners(u32, f32, f32, f32, f32);
extern void gui_element_set_fill_fraction(u32, u32, u32, f32, f32);
extern s32 gui_group_append_element_ntsc(u32, s32);
extern s32 gui_set_page_root_ntsc(s32, s32);

/* Builds the current player's health HUD widgets for the screen layout and registers them as UI
   root 8. */
void hud_health_build_ui(void)
{
    s32 player = gui_context_current();
    Bar *hud = &hud_health[player];
    u32 top, bottom;
    f32 left, y, right, base;

    switch (ui_player_get_layout_ntsc(player)) {
    case 0:
        gui_layout_instantiate_ntsc(&health_hud_widgets, 7, -1);
        gui_layout_instantiate_ntsc(&hud_health_gui, 10, -1);
        gui_element_set_text_ntsc(ui_id_offset(&health_hud_widgets, 14), (u32)hud->label);
        break;
    case 1:
        gui_layout_instantiate_ntsc(&health_hud_widgets, 7, -1);
        gui_layout_instantiate_ntsc(&hud_health_gui, 11, -1);
        gui_element_set_text_ntsc(ui_id_offset(&health_hud_widgets, 14), (u32)hud->label);
        break;
    case 2:
        gui_layout_instantiate_ntsc(&health_hud_widgets, 8, -1);
        gui_layout_instantiate_ntsc(&hud_health_gui, 10, -1);
        break;
    case 3:
        gui_layout_instantiate_ntsc(&health_hud_widgets, 8, -1);
        gui_layout_instantiate_ntsc(&hud_health_gui, 11, -1);
        break;
    case 4:
        gui_layout_instantiate_ntsc(&health_hud_widgets, 9, -1);
        gui_layout_instantiate_ntsc(&hud_health_gui, 12, -1);
        break;
    }
    gui_group_set_flag_ntsc(ui_id_offset(&health_hud_widgets, 2), 8, 1);
    gui_group_set_flag_ntsc(ui_id_offset(&health_hud_widgets, 3), 2, 1);
    gui_group_set_flag_ntsc(ui_id_offset(&hud_health_gui, 2), 8, 1);
    gui_group_set_flag_ntsc(ui_id_offset(&hud_health_gui, 3), 2, 1);
    if (is_online_game != 1) {
        bottom = ui_player_get_color(player, 0);
        top = ui_player_get_color(player, 2);
        gui_element_set_corner_colors_ntsc(ui_id_offset(&health_hud_widgets, 10), top, bottom, top, bottom);
        if (hud->value >= 100.0f) {
            gui_element_get_rect_ntsc(ui_id_offset(&health_hud_widgets, 6), &left, &y, &right, &base);
            gui_element_set_rect_corners(ui_id_offset(&health_hud_widgets, 6), left, y, right - 0.03f, base);
        }
    }
    gui_element_set_fill_fraction(ui_id_offset(&health_hud_widgets, 6), ui_id_offset(&health_hud_widgets, 8), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&health_hud_widgets, 6), ui_id_offset(&health_hud_widgets, 7), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&hud_health_gui, 6), ui_id_offset(&hud_health_gui, 8), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&hud_health_gui, 6), ui_id_offset(&hud_health_gui, 7), 0, 1.0f, 0.0f);
    gui_context_select_pal(ui_id_offset(&health_hud_widgets, -1));
    gui_group_append_element_ntsc(ui_id_offset(&health_hud_widgets, -1), health_hud_widgets);
    gui_group_append_element_ntsc(ui_id_offset(&health_hud_widgets, -1), hud_health_gui);
    gui_set_page_root_ntsc(8, ui_id_offset(&health_hud_widgets, -1));
}
