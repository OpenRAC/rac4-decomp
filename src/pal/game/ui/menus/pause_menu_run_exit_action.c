#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void level_change_request(s32, s32, s32);
extern s32 game_state_request(s32, s32, s32, s32, u8 *);
extern s32 game_state_request_previous(s32, s32);
extern void game_request_level_one(void);

typedef struct {
    s32 mode;
    u8 pad[0x4B];
    u8 active;
    s32 field50;
    s32 dispatchMode;
    s32 argument;
} State;

extern State pause_menu;

void pause_menu_run_exit_action(void) {
    switch (pause_menu.dispatchMode) {
    case 5:
        game_request_level_one();
        game_state_request_previous(0, 0);
        break;
    case 3:
        game_state_request(4, 1, 10, 0, NULL);
        break;
    case 1:
        level_change_request(pause_menu.argument, 0, -1);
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
