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
extern s32 D_00221728;
extern s32 D_00221730;
extern s32 is_online_game;

extern s32 func_00497810(u32);
extern void func_00501638(s32 *, s32, s32);
extern s32 gui_element_set_text(s32, u32);
extern s32 gui_group_set_flag(u32, s32, s32);
extern u32 func_004989C0(s32, s32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_element_get_rect(u32, f32 *, f32 *, f32 *, f32 *);
extern s32 func_00504840(u32, f32, f32, f32, f32);
extern void gui_element_set_fill_fraction(u32, u32, u32, f32, f32);
extern s32 gui_group_append_element(u32, s32);
extern s32 func_00505B70(s32, s32);

/* Builds the current player's health HUD widgets for the screen layout and registers them as UI
   root 8. */
void func_004A6FE0(void)
{
    s32 player = gui_context_current();
    Bar *hud = &hud_health[player];
    u32 top, bottom;
    f32 left, y, right, base;

    switch (func_00497810(player)) {
    case 0:
        func_00501638(&D_00221728, 7, -1);
        func_00501638(&D_00221730, 10, -1);
        gui_element_set_text(ui_id_offset(&D_00221728, 14), (u32)hud->label);
        break;
    case 1:
        func_00501638(&D_00221728, 7, -1);
        func_00501638(&D_00221730, 11, -1);
        gui_element_set_text(ui_id_offset(&D_00221728, 14), (u32)hud->label);
        break;
    case 2:
        func_00501638(&D_00221728, 8, -1);
        func_00501638(&D_00221730, 10, -1);
        break;
    case 3:
        func_00501638(&D_00221728, 8, -1);
        func_00501638(&D_00221730, 11, -1);
        break;
    case 4:
        func_00501638(&D_00221728, 9, -1);
        func_00501638(&D_00221730, 12, -1);
        break;
    }
    gui_group_set_flag(ui_id_offset(&D_00221728, 2), 8, 1);
    gui_group_set_flag(ui_id_offset(&D_00221728, 3), 2, 1);
    gui_group_set_flag(ui_id_offset(&D_00221730, 2), 8, 1);
    gui_group_set_flag(ui_id_offset(&D_00221730, 3), 2, 1);
    if (is_online_game != 1) {
        bottom = func_004989C0(player, 0);
        top = func_004989C0(player, 2);
        gui_element_set_corner_colors(ui_id_offset(&D_00221728, 10), top, bottom, top, bottom);
        if (hud->value >= 100.0f) {
            gui_element_get_rect(ui_id_offset(&D_00221728, 6), &left, &y, &right, &base);
            func_00504840(ui_id_offset(&D_00221728, 6), left, y, right - 0.03f, base);
        }
    }
    gui_element_set_fill_fraction(ui_id_offset(&D_00221728, 6), ui_id_offset(&D_00221728, 8), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&D_00221728, 6), ui_id_offset(&D_00221728, 7), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&D_00221730, 6), ui_id_offset(&D_00221730, 8), 0, 1.0f, 0.0f);
    gui_element_set_fill_fraction(ui_id_offset(&D_00221730, 6), ui_id_offset(&D_00221730, 7), 0, 1.0f, 0.0f);
    func_00506B70(ui_id_offset(&D_00221728, -1));
    gui_group_append_element(ui_id_offset(&D_00221728, -1), D_00221728);
    gui_group_append_element(ui_id_offset(&D_00221728, -1), D_00221730);
    func_00505B70(8, ui_id_offset(&D_00221728, -1));
}
