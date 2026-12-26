#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void func_00498CF8(void);
extern void ui_player_leave_menu(s32, s32);
extern s32 current_challenge_index;
extern u8 D_0021F938;
extern u8 D_0021F93A;
extern u8 D_0021F939;

// When `current_challenge_index` is not -1: run func_00498CF8, clear the bytes D_0021F938,
// D_0021F93A and D_0021F939 and call `ui_player_leave_menu`(index, -1).
void arena_menu_close_all(void) {
    s32 index = gui_context_current();
    if (current_challenge_index != -1) {
        func_00498CF8();
        D_0021F938 = 0;
        D_0021F93A = 0;
        D_0021F939 = 0;
        ui_player_leave_menu(index, -1);
    }
}
