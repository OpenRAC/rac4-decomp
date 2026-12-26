#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void card_screen_update_common_save_forced(void);
extern void card_screen_update_common_save(void);
extern void card_screen_update_common_load(void);
extern void card_screen_update_timed(void);
extern void card_screen_update_checked(void);
extern void card_screen_wait(void);
extern void card_screen_update_load(void);
extern void card_screen_run_callback(void);
extern void game_state_request_previous(s32, s32);
s32 card_screen_mode = 0;

/* from rac3-decomp's func_003B3910 */
void card_screen_update(void) {
    switch (card_screen_mode) {
    case 1:
        card_screen_update_common_save_forced();
        break;
    case 2:
        card_screen_update_common_save();
        break;
    case 3:
        card_screen_update_common_load();
        break;
    case 7:
        card_screen_update_timed();
        break;
    case 8:
        card_screen_update_checked();
        break;
    case 5:
        card_screen_wait();
        break;
    case 4:
        card_screen_update_load();
        break;
    case 6:
        card_screen_run_callback();
        break;
    case 0:
    default:
        game_state_request_previous(0, 0);
        break;
    }
}
