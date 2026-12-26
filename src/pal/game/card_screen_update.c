/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/3B3050.c func_003B3910.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

s32 card_screen_mode = 0;
extern void card_screen_update_common_save_forced(void);
extern void card_screen_update_common_save(void);
extern void card_screen_update_common_load(void);
extern void card_screen_update_timed(void);
extern void card_screen_update_checked(void);
extern void card_screen_wait(void);
extern void card_screen_update_load(void);
extern void card_screen_run_callback(void);
extern s32 game_state_request_previous(s32, s32);
void card_screen_update(void)
{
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
