#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void level_change_request(s32, s32, s32);
extern s32 game_state_request(s32, s32, s32, u32, u32);
extern void game_state_request_previous(s32, s32);
extern void game_request_level_one(void);
extern s32 pause_menu[];

/* Dispatches a handler based on the current mode at offset 0x54. */
void pause_menu_run_exit_action(void) {
    switch (pause_menu[0x15]) {
    case 5:
        game_request_level_one();
        game_state_request_previous(0, 0);
        break;
    case 3:
        game_state_request(4, 1, 10, 0, 0);
        break;
    case 1:
        level_change_request(pause_menu[0x16], 0, -1);
        game_state_request_previous(0, 0);
        break;
    case 6:
        game_state_request_previous(0, 0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    }
}
