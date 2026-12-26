#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void memcard_request(s32, s32, s32, s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void card_screen_close(void);
extern void memcard_queue_common_load(void);

s32 card_screen_step = 0;

/* Advance a state counter, running setup, tick and teardown routines per state. */
void card_screen_update_common_load(void) {
    s32 v1 = card_screen_step;

    switch (v1) {
    case 0:
        memcard_request(3, 0, (s32)memcard_queue_common_load, 0);
        /* fall through */
    case 1:
        game_state_request(4, 1, 1, 0, 0);
        v1 = card_screen_step;
        v1 = v1 + 1;
        card_screen_step = v1;
        return;
    case 2:
        card_screen_close();
        break;
    }
}
