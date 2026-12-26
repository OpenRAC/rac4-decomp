#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 unknown0[8];
    s32 mode;
    u32 unknownC;
    s32 active;
    u8 unknown14[0x1D0];
    s32 pending;
} State;

extern State memcard_state_pal[];
extern s32 is_online_game;
extern u32 memcard_request_flags;
extern void memcard_screen_set_state(s32 state);

/* Memory card screen handler: goes to state 4 without a PS2 card, else picks the next state from
   the queued error and the pending request bits (30, 29, 12, 1 or 5). */
void memcard_screen_update_ready(void)
{
    if (memcard_state_pal[0].mode != 2) {
        memcard_screen_set_state(4);
    } else if (!is_online_game && memcard_state_pal[0].pending) {
        memcard_screen_set_state(1);
    } else if (memcard_request_flags & 4) {
        memcard_screen_set_state(30);
    } else if (memcard_request_flags & 2) {
        memcard_screen_set_state(29);
    } else if (memcard_request_flags & 0x800) {
        memcard_screen_set_state(12);
    } else if (memcard_state_pal[0].mode == 2 && memcard_state_pal[0].active) {
        memcard_screen_set_state(5);
    }
}
