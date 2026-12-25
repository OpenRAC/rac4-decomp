#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[8];
    s32 (*f8)(s32);
} Type3;

extern s32 text_get(s32);
extern void func_004A01F0(s32 arg0, s32 arg1);
extern void pause_menu_clear_items(s32 arg0);
extern void pause_menu_add_item(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern void pause_menu_show_list(s32 arg0, void *arg1, s32 arg2);

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x1F0];
} Type1;

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Type1 pause_menu_states[];
extern char func_004B6BA0[];
extern char pause_menu_open_screen_9[];
extern char func_004B7028[];
extern char func_004B7080[];
extern char pause_menu_open_screen_8[];
extern char func_004B7130[];
extern char func_004B71D0[];

/* Fills and opens the second pause menu page, whose first one or two entries depend on the game
   mode and on what `class_vtable_get` allows. */
void func_004B6378(s32 player) {
    Type3 *obj;

    func_004A01F0(player, pause_menu_states[player].f4);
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
        cb2 = func_004B7028;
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
    pause_menu_add_item(player, text_get(0x2F25), func_004B7080, 1);
    pause_menu_add_item(player, text_get(0x143), pause_menu_open_screen_8, 1);
    pause_menu_add_item(player, text_get(0x144), func_004B7130, 1);
    pause_menu_add_item(player, text_get(0x239B), func_004B71D0, 1);
    pause_menu_add_item(player, text_get(0x362D), func_004B6BA0 + 8, 1);
    pause_menu_show_list(player, func_004B6BA0 + 8, text_get(0x107));
}
