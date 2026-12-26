#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 (*f8)(s32);
} ClassVtable;

typedef struct {
    s32 main_page_selection;
    u8 pad04[0x10];
    u8 layout_row_text[0x40];
    u8 invert_yaw_row_text[0x40];
    u8 invert_pitch_row_text[0x40];
    u8 turn_speed_row_text[0x40];
    u8 item_flag_row_text[0x40];
    u8 mirrored_row_text[0xA4];
} PauseMenuState;

typedef struct {
    u8 pad0[0x1C5];
    u8 f1C5;
    u8 pad1C6[0x304 - 0x1C6];
} LevelProgress;

extern PauseMenuState pause_menu_states[];
extern s32 is_online_game;
extern s32 *hero_count_ptr;
extern s32 current_level;
extern u8 level_progress[];
u8 D_0021F7E8 = 1;

extern s32 text_get(s32);
extern ClassVtable *class_vtable_get(s32, s32, s32);
extern void ui_list_set_selection(s32, s32);
extern void pause_menu_format_control_layout_row(s32);
extern void pause_menu_format_invert_yaw_row(s32);
extern void pause_menu_format_invert_pitch_row(s32);
extern void pause_menu_format_percent_row(s32);
extern void pause_menu_format_toggle_row(s32);
extern void pause_menu_format_help_messages_row(s32);
extern void pause_menu_clear_items(s32);
extern void pause_menu_add_item(s32, void *, void *, s32);
extern void pause_menu_show_list(s32, void *, s32);
extern s32 pause_menu_is_open_sound_requested(void);
extern void pause_menu_clear_open_sound_request(void);
extern void ui_play_sound(s32);

extern void pause_menu_main_page_back(void);
extern void pause_menu_open_screen_4(void);
extern void pause_menu_open_screen_2_or_14(void);
extern void pause_menu_open_screen_3(void);
extern void pause_menu_open_item_select(void);
extern void pause_menu_open_second_page(void);
extern void pause_menu_open_screen_13(void);
extern void pause_menu_open_screen_30(void);
extern void controls_menu_cycle_layout(void);
extern void controls_menu_toggle_invert_yaw(void);
extern void controls_menu_toggle_invert_pitch(void);
extern void controls_menu_cycle_turn_speed(void);
extern void controls_menu_toggle_item_flag(void);
extern void pause_menu_toggle_help_messages(void);
extern void menu_open_quit_prompt(void);

/* Fills and opens the first page of a player's pause menu: control settings when `is_online_game` is
   1, otherwise the main entries, some disabled by level and progress. */
void pause_menu_build_main_page(s32 player) {
    PauseMenuState *menu = &pause_menu_states[player];

    ui_list_set_selection(player, menu->main_page_selection);
    pause_menu_clear_items(player);
    if (is_online_game == 1) {
        pause_menu_add_item(player, menu->layout_row_text, controls_menu_cycle_layout, 1);
        pause_menu_add_item(player, menu->invert_yaw_row_text, controls_menu_toggle_invert_yaw, 1);
        pause_menu_add_item(player, menu->invert_pitch_row_text, controls_menu_toggle_invert_pitch, 1);
        pause_menu_add_item(player, menu->turn_speed_row_text, controls_menu_cycle_turn_speed, 1);
        pause_menu_add_item(player, menu->item_flag_row_text, controls_menu_toggle_item_flag, 1);
        if (*hero_count_ptr == 1) {
            pause_menu_add_item(player, menu->mirrored_row_text, pause_menu_toggle_help_messages, 1);
            pause_menu_format_help_messages_row(player);
        }
        pause_menu_format_control_layout_row(player);
        pause_menu_format_invert_yaw_row(player);
        pause_menu_format_invert_pitch_row(player);
        pause_menu_format_percent_row(player);
        pause_menu_format_toggle_row(player);
        pause_menu_add_item(player, (void *)text_get(0x239B), menu_open_quit_prompt, 1);
    } else {
        s32 level = current_level;
        s32 s5;
        s32 v;
        s32 s6;
        s32 s4;
        ClassVtable *obj;
        void *text;
        void *cb;

        s5 = 0;
        if ((level != 1 && level != 0x15) || (v = level_progress[((level - 1) % 20) * 0x304 + 0x1C5]) > 0) {
            s5 = 1;
        }
        s6 = 0;
        if (level == 0xF || level == 0x23) {
            s6 = 1;
        }
        s4 = 0;
        obj = class_vtable_get(0x2120, 0, 0xC);
        text = (void *)text_get(0x102);
        cb = pause_menu_open_screen_4;
        if (obj == NULL || obj->f8 == NULL || obj->f8(0) == 0) {
            s4 = 1;
        }
        pause_menu_add_item(player, text, cb, s4);
        pause_menu_add_item(player, (void *)text_get(0x174), pause_menu_open_screen_2_or_14, s5);
        pause_menu_add_item(player, (void *)text_get(0x2F21), pause_menu_open_screen_3, (s5 != 0 && s6 == 0) ? 1 : 0);
        pause_menu_add_item(player, (void *)text_get(0x237A), pause_menu_open_item_select, 1);
        pause_menu_add_item(player, (void *)text_get(0x106), pause_menu_open_screen_30, 1);
        pause_menu_add_item(player, (void *)text_get(0x107), pause_menu_open_second_page, 1);
        pause_menu_add_item(player, (void *)text_get(0x237C), pause_menu_open_screen_13, 1);
    }
    pause_menu_add_item(player, (void *)text_get(0x362D), pause_menu_main_page_back, 1);
    pause_menu_show_list(player, pause_menu_main_page_back, 0);
    if (pause_menu_is_open_sound_requested() != 0) {
        ui_play_sound(1);
        pause_menu_clear_open_sound_request();
    } else if (D_0021F7E8 != 0) {
        ui_play_sound(1);
    }
    D_0021F7E8 = 1;
}
