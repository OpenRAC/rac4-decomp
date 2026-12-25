/* cflags: -Wuninitialized */
#include "pal/decomp.h"
#include "names/game.h"
#include "names/game_data.h"
typedef long long s128; typedef unsigned long long u128;

s32 text_get(M2C_UNK);
void func_004A01F0(s32, s32);
void pause_menu_clear_items(s32);
void pause_menu_add_item(s32, s32, s32, s32);
typedef int (*Callback)();
M2C_UNK pause_menu_show_list(s32, Callback, s32);
extern u8 D_00171B66[];
u8 D_0021F7E9 = 0;
typedef struct { u8 pad[12]; s32 value; u8 tail[488]; } Record;
extern Record pause_menu_states[];
extern int D_004B6C58();
extern int D_004B72E8();
extern int D_004B7558();
extern int D_004B75B8();
extern int D_004B7610();
extern int D_004B7668();

/* Fills and opens the fourth pause menu page; two entries are enabled only when D_00171B66 or
   D_0021F7E9 is set. */
void func_004B6740(s32 player) {
    M2C_UNK unlocked;

    unlocked = 0;
    func_004A01F0(player, pause_menu_states[player].value);
    pause_menu_clear_items(player);
    pause_menu_add_item(player, text_get(0x235F), (s32)&D_004B72E8, 1);
    pause_menu_add_item(player, text_get(0x31D5), (s32)&D_004B7668, 1);
    pause_menu_add_item(player, text_get(0x31D4), (s32)&D_004B75B8, 1);
    if ((D_00171B66[0] != 0) || (D_0021F7E9 != 0)) {
        unlocked = 1;
    }
    pause_menu_add_item(player, text_get(0x3264), (s32)&D_004B7610, unlocked);
    pause_menu_add_item(player, text_get(0x31D3), (s32)&D_004B7558, unlocked);
    pause_menu_add_item(player, text_get(0x362D), (s32)&D_004B6C58, 1);
    pause_menu_show_list(player, &D_004B6C58, text_get(0x31CF));
}
