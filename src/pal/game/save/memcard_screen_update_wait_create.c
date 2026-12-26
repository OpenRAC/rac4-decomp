#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 memcard_screen_set_state(s32);
extern s32 memcard_state_pal[];
extern s32 memcard_request_flags;

s32 memcard_requested_slot = -1;
void (*D_0021F1E8)(void) = 0;

/* Memory card screen handler: once the card job is idle with nothing queued, goes to state 20 on
   an error. Otherwise it applies a requested save slot, goes to state 18 and runs the callback
   at D_0021F1E8. */
void memcard_screen_update_wait_create(void)
{
    if (memcard_state_pal[113] != 2) {
        return;
    }
    if (memcard_state_pal[115] >= 0) {
        return;
    }
    if (memcard_state_pal[117] != 0) {
        memcard_screen_set_state(20);
    } else {
        memcard_state_pal[108] = 0;
        ((u16 *)memcard_state_pal)[12] = 0;
        if (memcard_request_flags & 0x1000) {
            ((u16 *)memcard_state_pal)[12] = memcard_requested_slot;
            memcard_request_flags &= -0x1001;
            memcard_requested_slot = -1;
        }
        memcard_screen_set_state(18);
    }
    if (D_0021F1E8 != 0) {
        D_0021F1E8();
        D_0021F1E8 = 0;
    }
}
