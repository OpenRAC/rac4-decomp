#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad[0x5C];
    char name[6];
    char text[0x2E];
    f32 f90;
    s32 state;
    char tail[0x20];
} Type1;

extern s32 libc_strlen(char *);
extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern void func_00454350(s32);
extern s32 font_string_width_scaled(char *, s32, f32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004A89A0(s32 arg0, s32 arg1);
extern void gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern char D_0021F6D0[];
extern char D_0021F6D8[];
extern f32 ui_text_scale_x;
extern f32 ui_screen_width;
extern s32 D_00221650;
extern Type1 quick_select[];

/* Writes a player's maximum ammo text (none when zero) and, if its length changed, rewrites the
   ammo text and places the separator and maximum after it. */
void func_004A8778(s32 player, s32 max_ammo)
{
    Type1 *menu = &quick_select[player];
    s32 old_width = menu->state;
    f32 x;
    f32 y;
    f32 z;
    f32 amount;

    if (max_ammo == 0) {
        libc_sprintf(menu->text, D_0021F6D0);
        libc_sprintf(menu->name, D_0021F6D0);
        menu->state = 0;
    } else {
        libc_sprintf(menu->text, D_0021F6D8, max_ammo);
        menu->state = libc_strlen(menu->text);
    }
    if (menu->state != old_width) {
        func_004A89A0(player, 0);
        func_00454350(0);
        gui_element_get_size(ui_id_offset(&D_00221650, 0x30), &x, &y);
        if (menu->name != 0 && x != 0.0f) {
            amount = (f32)font_string_width_scaled(menu->name, -1, x * ui_text_scale_x) / ui_screen_width;
        } else {
            amount = 0.0f;
        }
        menu->f90 = amount;
        if (amount > 1.0f) {
            menu->f90 = amount * 0.001953125f;
        }
        gui_element_get_position(ui_id_offset(&D_00221650, 0x30), &x, &z);
        gui_element_get_position(ui_id_offset(&D_00221650, 0x31), &z, &y);
        gui_element_set_position(ui_id_offset(&D_00221650, 0x31), x + menu->f90, y);
        gui_element_get_position(ui_id_offset(&D_00221650, 0x32), &z, &y);
        gui_element_set_position(ui_id_offset(&D_00221650, 0x32), x + menu->f90 + 0.025f, y);
    }
}
