#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef void (*MenuCallback)(s32);

typedef struct {
    u8 pad00[8];
    s32 selection;
    u8 pad0C[0x1F8 - 0xC];
} MenuState;

extern MenuState pause_menu_states[];
extern s32 current_level;
extern char *text_get(s32);
extern void ui_list_set_selection(s32, s32);
extern void pause_menu_clear_items(s32);
extern void pause_menu_add_item(s32, const char *, MenuCallback, s32);
extern void pause_menu_show_list(s32, MenuCallback, const char *);
extern void pause_menu_third_page_back(s32);
extern void pause_menu_open_leaderboard(s32);
extern void pause_menu_open_cheat_menu(s32);
extern void pause_menu_open_level_challenge_menu(s32);
extern void pause_menu_open_skin_menu(s32);
extern void pause_menu_open_results_menu(s32);
extern void pause_menu_open_fourth_page(s32);

static __inline__ s32 menuFlag(u8 enabled)
{
    return enabled != 0;
}

/* Fills and opens a pause menu page of seven entries; the first is disabled on levels 15 and 35. */
void pause_menu_build_third_page(s32 player)
{
    const char *label;

    ui_list_set_selection(player, pause_menu_states[player].selection);
    pause_menu_clear_items(player);
    label = text_get(0x2383);
    pause_menu_add_item(player, label, pause_menu_open_level_challenge_menu, menuFlag(current_level != 15 && current_level != 35));
    pause_menu_add_item(player, text_get(0x3469), pause_menu_open_leaderboard, 1);
    pause_menu_add_item(player, text_get(0x31CE), pause_menu_open_results_menu, 1);
    pause_menu_add_item(player, text_get(0x01C1), pause_menu_open_cheat_menu, 1);
    pause_menu_add_item(player, text_get(0x139E), pause_menu_open_skin_menu, 1);
    pause_menu_add_item(player, text_get(0x31CF), pause_menu_open_fourth_page, 1);
    pause_menu_add_item(player, text_get(0x362D), pause_menu_third_page_back, 1);
    pause_menu_show_list(player, pause_menu_third_page_back, text_get(0x237C));
}
