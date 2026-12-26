/* cflags: -Wuninitialized */
#include "pal/decomp.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef long long s128; typedef unsigned long long u128;

s32 text_get(M2C_UNK);
void ui_list_set_selection(s32, s32);
void pause_menu_clear_items(s32);
void pause_menu_add_item(s32, s32, s32, s32);
typedef int (*Callback)();
M2C_UNK pause_menu_show_list(s32, Callback, s32);
extern u8 player_challenge_mode[];
u8 D_0021F7E9 = 0;
typedef struct { u8 pad[12]; s32 value; u8 tail[488]; } Record;
extern Record pause_menu_states[];
extern int pause_menu_fourth_page_back();
extern int pause_menu_open_tip_menu();
extern int pause_menu_open_credits();
extern int pause_menu_open_picture_gallery();
extern int pause_menu_open_info_menu();
extern int pause_menu_open_small_gallery();

/* Fills and opens the fourth pause menu page; two entries are enabled only when `player_challenge_mode` or
   D_0021F7E9 is set. */
void pause_menu_build_fourth_page(s32 player) {
    M2C_UNK unlocked;

    unlocked = 0;
    ui_list_set_selection(player, pause_menu_states[player].value);
    pause_menu_clear_items(player);
    pause_menu_add_item(player, text_get(0x235F), (s32)&pause_menu_open_tip_menu, 1);
    pause_menu_add_item(player, text_get(0x31D5), (s32)&pause_menu_open_small_gallery, 1);
    pause_menu_add_item(player, text_get(0x31D4), (s32)&pause_menu_open_picture_gallery, 1);
    if ((player_challenge_mode[0] != 0) || (D_0021F7E9 != 0)) {
        unlocked = 1;
    }
    pause_menu_add_item(player, text_get(0x3264), (s32)&pause_menu_open_info_menu, unlocked);
    pause_menu_add_item(player, text_get(0x31D3), (s32)&pause_menu_open_credits, unlocked);
    pause_menu_add_item(player, text_get(0x362D), (s32)&pause_menu_fourth_page_back, 1);
    pause_menu_show_list(player, &pause_menu_fourth_page_back, text_get(0x31CF));
}
