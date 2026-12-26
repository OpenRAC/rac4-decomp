#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void game_state_request_previous(s32 arg0, s32 arg1);
extern void card_screen_close(void);
extern void (*card_screen_pending_callback)(void);

s32 card_screen_step = 0;

/* Steps the card screen: first runs and clears a pending callback, then moves on until it calls
   `card_screen_close` each frame. */
void card_screen_run_callback(void) {
    s32 v1 = card_screen_step;

    switch (v1) {
    case 0:
        if (card_screen_pending_callback != 0) {
            card_screen_pending_callback();
            card_screen_pending_callback = 0;
        }
        game_state_request_previous(0, 0);
        v1 = card_screen_step;
        v1 = v1 + 1;
        card_screen_step = v1;
        break;
    case 1:
        card_screen_step = 2;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
