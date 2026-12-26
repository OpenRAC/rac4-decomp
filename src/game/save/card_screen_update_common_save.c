#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void memcard_request(s32, s32, void *, s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void card_screen_close(void);
extern void memcard_queue_common_save(void);

s32 card_screen_step = 0;

/* Dispatch on the `card_screen_step` state counter: state 0 sets up, state 1 ticks the counter, state 2 clears the flag */
void card_screen_update_common_save(void) {
    s32 state = card_screen_step;
    switch (state) {
    case 0:
        memcard_request(1, 0, memcard_queue_common_save, 0);
        /* fall through */
    case 1:
        game_state_request(4, 1, 1, 0, 0);
        state = card_screen_step;
        state = state + 1;
        card_screen_step = state;
        break;
    case 2:
        card_screen_close();
        break;
    }
}
