#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 (*f8)(s32);
} Type3;

typedef struct {
    s32 f00;
    u8 pad04[0x10];
    u8 f14[0x40];
    u8 f54[0x40];
    u8 f94[0x40];
    u8 fD4[0x40];
    u8 f114[0x40];
    u8 f154[0xA4];
} MenuState;

typedef struct {
    u8 pad0[0x1C5];
    u8 f1C5;
    u8 pad1C6[0x304 - 0x1C6];
} PlanetInfo;

extern MenuState pause_menu_states[];
extern s32 is_online_game;
extern s32 *hero_count_ptr;
extern s32 current_level;
extern u8 level_progress[];
u8 D_0021F7E8 = 1;

extern s32 text_get(s32);
extern Type3 *class_vtable_get(s32, s32, s32);
extern void func_004A01F0(s32, s32);
extern void func_004B59B8(s32);
extern void func_004B5A60(s32);
extern void func_004B5B20(s32);
extern void pause_menu_format_percent_row(s32);
extern void func_004B5CA0(s32);
extern void func_004B5D68(s32);
extern void pause_menu_clear_items(s32);
extern void pause_menu_add_item(s32, void *, void *, s32);
extern void pause_menu_show_list(s32, void *, s32);
extern s32 func_00498D10(void);
extern void func_00498D08(void);
extern void func_00497980(s32);

extern void func_004B6B50(void);
extern void pause_menu_open_screen_4(void);
extern void pause_menu_open_screen_2_or_14(void);
extern void pause_menu_open_screen_3(void);
extern void func_004B6E58(void);
extern void func_004B6EB0(void);
extern void pause_menu_open_screen_13(void);
extern void pause_menu_open_screen_30(void);
extern void func_004B76C0(void);
extern void func_004B7750(void);
extern void func_004B77F0(void);
extern void func_004B7890(void);
extern void func_004B7968(void);
extern void func_004B79F8(void);
extern void func_004B7B58(void);

/* Fills and opens the first page of a player's pause menu: control settings when `is_online_game` is
   1, otherwise the main entries, some disabled by level and progress. */
void func_004B5FF0(s32 player) {
    MenuState *menu = &pause_menu_states[player];

    func_004A01F0(player, menu->f00);
    pause_menu_clear_items(player);
    if (is_online_game == 1) {
        pause_menu_add_item(player, menu->f14, func_004B76C0, 1);
        pause_menu_add_item(player, menu->f54, func_004B7750, 1);
        pause_menu_add_item(player, menu->f94, func_004B77F0, 1);
        pause_menu_add_item(player, menu->fD4, func_004B7890, 1);
        pause_menu_add_item(player, menu->f114, func_004B7968, 1);
        if (*hero_count_ptr == 1) {
            pause_menu_add_item(player, menu->f154, func_004B79F8, 1);
            func_004B5D68(player);
        }
        func_004B59B8(player);
        func_004B5A60(player);
        func_004B5B20(player);
        pause_menu_format_percent_row(player);
        func_004B5CA0(player);
        pause_menu_add_item(player, (void *)text_get(0x239B), func_004B7B58, 1);
    } else {
        s32 level = current_level;
        s32 s5;
        s32 v;
        s32 s6;
        s32 s4;
        Type3 *obj;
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
        pause_menu_add_item(player, (void *)text_get(0x237A), func_004B6E58, 1);
        pause_menu_add_item(player, (void *)text_get(0x106), pause_menu_open_screen_30, 1);
        pause_menu_add_item(player, (void *)text_get(0x107), func_004B6EB0, 1);
        pause_menu_add_item(player, (void *)text_get(0x237C), pause_menu_open_screen_13, 1);
    }
    pause_menu_add_item(player, (void *)text_get(0x362D), func_004B6B50, 1);
    pause_menu_show_list(player, func_004B6B50, 0);
    if (func_00498D10() != 0) {
        func_00497980(1);
        func_00498D08();
    } else if (D_0021F7E8 != 0) {
        func_00497980(1);
    }
    D_0021F7E8 = 1;
}
