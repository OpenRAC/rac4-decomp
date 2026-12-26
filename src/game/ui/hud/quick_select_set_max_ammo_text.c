#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x5C];
    char name[6];
    char text[0x2E];
    f32 ammo_text_width;
    s32 state;
    char tail[0x20];
} QuickSelectState;

extern s32 libc_strlen(char *);
extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern void font_select(s32);
extern s32 font_string_width_scaled(char *, s32, f32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void quick_select_set_ammo_text(s32 arg0, s32 arg1);
extern void gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern char quick_select_no_ammo_text[];
extern char quick_select_max_ammo_format[];
extern f32 ui_text_scale_x;
extern f32 ui_screen_width;
extern s32 quick_select_widgets;
extern QuickSelectState quick_select[];

/* Writes a player's maximum ammo text (none when zero) and, if its length changed, rewrites the
   ammo text and places the separator and maximum after it. */
void quick_select_set_max_ammo_text(s32 player, s32 max_ammo)
{
    QuickSelectState *menu = &quick_select[player];
    s32 old_width = menu->state;
    f32 x;
    f32 y;
    f32 z;
    f32 amount;

    if (max_ammo == 0) {
        libc_sprintf(menu->text, quick_select_no_ammo_text);
        libc_sprintf(menu->name, quick_select_no_ammo_text);
        menu->state = 0;
    } else {
        libc_sprintf(menu->text, quick_select_max_ammo_format, max_ammo);
        menu->state = libc_strlen(menu->text);
    }
    if (menu->state != old_width) {
        quick_select_set_ammo_text(player, 0);
        font_select(0);
        gui_element_get_size(ui_id_offset(&quick_select_widgets, 0x30), &x, &y);
        if (menu->name != 0 && x != 0.0f) {
            amount = (f32)font_string_width_scaled(menu->name, -1, x * ui_text_scale_x) / ui_screen_width;
        } else {
            amount = 0.0f;
        }
        menu->ammo_text_width = amount;
        if (amount > 1.0f) {
            menu->ammo_text_width = amount * 0.001953125f;
        }
        gui_element_get_position(ui_id_offset(&quick_select_widgets, 0x30), &x, &z);
        gui_element_get_position(ui_id_offset(&quick_select_widgets, 0x31), &z, &y);
        gui_element_set_position(ui_id_offset(&quick_select_widgets, 0x31), x + menu->ammo_text_width, y);
        gui_element_get_position(ui_id_offset(&quick_select_widgets, 0x32), &z, &y);
        gui_element_set_position(ui_id_offset(&quick_select_widgets, 0x32), x + menu->ammo_text_width + 0.025f, y);
    }
}
