#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern s32 gui_context_current(void);
extern void gui_release_page_root(s32 arg0);
extern s32 leaderboard_menus_short[];

// Takes the slot at index `gui_context_current`() (stride 0x528) of `leaderboard_menus_short`, and if its word 2 is set, frees it and clears the word.
void leaderboard_menu_release(void) {
    s32 *ent;
    s32 v;

    ent = (s32 *)((s8 *)leaderboard_menus_short + gui_context_current() * 0x528);
    gui_release_page_root(0xF);
    v = ent[2];
    if (v != 0) {
        asset_cache_release_handle(v);
        ent[2] = 0;
    }
}
