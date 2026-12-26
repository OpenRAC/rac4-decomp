/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Checks a loaded resource handle, clears three state flags and rebuilds the scene display list. */
extern void pause_menu_request_open_sound(void);
extern void ui_player_leave_menu(s32 arg0, s32 arg1);
extern s32 gui_context_current(void);
extern s32 current_challenge_index;

s8 D_0021F938 = 0;
s8 D_0021F939 = 0;
s8 D_0021F93A = 0;

/* When `current_challenge_index` is not -1, clears the three pending flags and closes the current player's menu
   stack. */
void star_map_close_all(void) {
    if (current_challenge_index != -1) {
        pause_menu_request_open_sound();
        D_0021F93A = 0;
        D_0021F939 = 0;
        D_0021F938 = 0;
        ui_player_leave_menu(gui_context_current(), -1);
    }
}
