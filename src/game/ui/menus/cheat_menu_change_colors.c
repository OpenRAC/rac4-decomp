#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[4];
    s32 element;
} UiListRow;

typedef struct {
    u8 pad0[0x70];
    UiListRow *row;
} CheatOption;

extern u8 cheat_menu_second_player_color_entry[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 first_player_color_cheat;
extern u8 second_player_color_cheat;

extern s32 ui_menu_input_player_get(void);
extern void cheat_menu_change_value(void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 text_get(s32);
extern void gui_element_set_text(s32, s32);
extern s32 ui_palette_get_color(s32, s32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern void gui_element_set_visible(s32, s64);

/* Steps the color option and redraws the two color swatches, showing either the value text or
   the swatches depending on the values and game mode. */
void cheat_menu_change_colors(CheatOption *arg0, s32 arg1) {
    s32 a, b, c;
    s32 flag;

    {
        void *p = cheat_menu_second_player_color_entry;
        if (is_online_game != 0 || D_0021EDD8 != 1 || ui_menu_input_player_get() == 0) {
            cheat_menu_change_value(arg0, arg1);
        } else {
            cheat_menu_change_value(p, arg1);
        }
    }
    {
        s32 id = ui_id_offset(&arg0->row->element, 2);
        gui_element_set_text(id, text_get(0x1BA));
    }
    a = ui_palette_get_color(first_player_color_cheat - 1, 1);
    b = ui_palette_get_color(first_player_color_cheat - 1, 0);
    c = ui_palette_get_color(first_player_color_cheat - 1, 2);
    gui_element_set_corner_colors(ui_id_offset(&arg0->row->element, 9), a, b, b, c);
    a = ui_palette_get_color(second_player_color_cheat - 1, 1);
    b = ui_palette_get_color(second_player_color_cheat - 1, 0);
    c = ui_palette_get_color(second_player_color_cheat - 1, 2);
    gui_element_set_corner_colors(ui_id_offset(&arg0->row->element, 6), a, b, b, c);

    flag = (first_player_color_cheat == 0);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        if (second_player_color_cheat != 0) {
            flag = 0;
        }
    }
    gui_element_set_visible(ui_id_offset(&arg0->row->element, 2), flag);
    gui_element_set_visible(ui_id_offset(&arg0->row->element, 7), !flag);
    {
        s32 id = ui_id_offset(&arg0->row->element, 4);
        s64 show = 0;
        s32 t;
        if (flag == 0 && is_online_game == 0) {
            show = (t = D_0021EDD8 == 1);
        }
        gui_element_set_visible(id, show);
    }
}
