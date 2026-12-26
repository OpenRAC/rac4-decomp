#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[8];
    s32 (*f8)(s32);
} ClassVtable;

extern s32 text_get(s32);
extern void ui_list_set_selection(s32 arg0, s32 arg1);
extern void pause_menu_clear_items(s32 arg0);
extern void pause_menu_add_item(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern void pause_menu_show_list(s32 arg0, void *arg1, s32 arg2);

typedef struct {
    s32 f0;
    s32 second_page_selection;
    u8 pad8[0x1F0];
} PauseMenuState;

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern PauseMenuState pause_menu_states[];
extern char pause_menu_second_page_back[];
extern char func_004B6BA0[];
extern char pause_menu_open_screen_9[];
extern char pause_menu_open_options[];
extern char pause_menu_open_av_options[];
extern char pause_menu_open_screen_8[];
extern char pause_menu_open_save_dialog[];
extern char pause_menu_open_multiplayer_prompt[];

/* Fills and opens the second pause menu page, whose first one or two entries depend on the game
   mode and on what `class_vtable_get` allows. */
void pause_menu_build_second_page(s32 player) {
    ClassVtable *obj;

    ui_list_set_selection(player, pause_menu_states[player].second_page_selection);
    pause_menu_clear_items(player);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        s32 flag = 0;
        s32 text;
        void *cb;
        s32 flag2;
        s32 text2;
        void *cb2;

        obj = class_vtable_get(0x2120, 0, 0xC);
        text = text_get(0x30F9);
        cb = pause_menu_open_screen_9;
        if (obj == NULL || obj->f8 == NULL || obj->f8(0) == 0) {
            flag = 1;
        }
        pause_menu_add_item(player, text, cb, flag);
        flag2 = 0;
        text2 = text_get(0x30FA);
        cb2 = pause_menu_open_options;
        if (obj == NULL || obj->f8 == NULL || obj->f8(1) == 0) {
            flag2 = 1;
        }
        pause_menu_add_item(player, text2, cb2, flag2);
    } else {
        s32 flag = 0;
        s32 text;
        void *cb;

        obj = class_vtable_get(0x2120, 0, 0xC);
        text = text_get(0x2F24);
        cb = pause_menu_open_screen_9;
        if (obj == NULL || obj->f8 == NULL || obj->f8(0) == 0) {
            flag = 1;
        }
        pause_menu_add_item(player, text, cb, flag);
    }
    pause_menu_add_item(player, text_get(0x2F25), pause_menu_open_av_options, 1);
    pause_menu_add_item(player, text_get(0x143), pause_menu_open_screen_8, 1);
    pause_menu_add_item(player, text_get(0x144), pause_menu_open_save_dialog, 1);
    pause_menu_add_item(player, text_get(0x239B), pause_menu_open_multiplayer_prompt, 1);
    pause_menu_add_item(player, text_get(0x362D), pause_menu_second_page_back, 1);
    pause_menu_show_list(player, pause_menu_second_page_back, text_get(0x107));
}
