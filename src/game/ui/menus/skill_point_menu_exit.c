#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void pause_menu_request_open_sound(void);
extern s32 gui_context_current(void);
extern void ui_player_leave_menu(s32, s32);
extern s32 current_challenge_index;
extern u8 D_0021F93B;
extern u8 D_0021F8E8;
extern u8 D_0021F939;
extern u8 D_0021F93A;
extern u8 D_0021F938;

/* Unless `current_challenge_index` is -1: calls `pause_menu_request_open_sound`, clears five flag bytes and calls `ui_player_leave_menu`(`gui_context_current`(), -1). */
void skill_point_menu_exit(void) {
    if (current_challenge_index != -1) {
        pause_menu_request_open_sound();
        D_0021F93B = 0;
        D_0021F8E8 = 0;
        D_0021F939 = 0;
        D_0021F93A = 0;
        D_0021F938 = 0;
        ui_player_leave_menu(gui_context_current(), -1);
    }
}
