#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void challenge_menu_row_set_rating_icons(s32 *arg0, s32 arg1, s32 arg2);
extern u32 challenge_menu_row_color(void *p, s32 a);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern void *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern u8 level_progress_short[];
extern u8 challenge_menus_short[];

/* Fills one list row: a heading shows only its title; a challenge shows its name, its saved
   icons and a color that depends on its state and on being selected. */
void challenge_menu_draw_row(u8 *list, u8 *row, s32 index) {
    s32 completed;
    s32 icon_count;
    u8 *data;
    u8 *menu;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    completed = 0;
    icon_count = 0;
    menu = challenge_menus_short + gui_context_current() * 0xB30;
    data = *(u8 **)(row + 8);
    if (*(s32 *)(data + 8) == 1) {
        temp_s0 = ui_id_offset((s32 *)(row + 4), 9);
        gui_element_set_text(temp_s0, text_get(*(s32 *)(data + 0xC)));
        gui_element_set_visible(ui_id_offset((s32 *)(row + 4), 9), 1);
        gui_element_set_visible(ui_id_offset((s32 *)(row + 4), 3), 0);
        gui_element_set_visible(ui_id_offset((s32 *)(row + 4), 2), 0);
    } else {
        u8 *s1;
        u8 *a0;

        s1 = challenge_def_get(challenge_id_get(*(s32 *)(menu + 0xB2C), *(s32 *)(data + 4)));
        temp_s0_2 = ui_id_offset((s32 *)(row + 4), 3);
        gui_element_set_text(temp_s0_2, text_get(*(s32 *)(s1 + 8)));
        a0 = (u8 *)(*(s32 *)(data + 4) * 0xC + ((*(s32 *)(menu + 0xB2C) - 1) % 20) * 0x304 + (s32)level_progress_short);
        completed = a0[9] != 0;
        if (completed != 0) {
            icon_count = a0[0xA];
        }
    }
    if (index == *(s32 *)(list + 0x54)) {
        gui_element_set_color(ui_id_offset((s32 *)(row + 4), 3), 0x80D0D0D0);
    } else {
        temp_s0_3 = ui_id_offset((s32 *)(row + 4), 3);
        gui_element_set_color(temp_s0_3, challenge_menu_row_color(data, 0));
    }
    challenge_menu_row_set_rating_icons((s32 *)row, completed, icon_count);
}
