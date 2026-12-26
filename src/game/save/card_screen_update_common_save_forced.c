#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void memcard_request(s32, s32, void *, s32);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern void card_screen_close(void);
extern char memcard_queue_common_save[];

s32 card_screen_step = 0;

/* Drives a small transition state machine: plays the start cue on state 0, advances the counter on state 1, clears the end flag on state 2 */
void card_screen_update_common_save_forced(void) {
    switch (card_screen_step) {
    case 0:
        memcard_request(2, 0, memcard_queue_common_save, 0);
        /* fall through */
    case 1:
        game_state_request(4, 1, 1, 0, 0);
        card_screen_step = card_screen_step + 1;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
