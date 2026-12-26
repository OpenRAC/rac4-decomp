#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 memcard_request_flags, is_online_game;
typedef struct {
    s32 port, slot, mode, free_kb, flags;
    char pad[0x1B0];
    s32 f1C4, f1C8, queued_state, f1D0, error, f1D8, f1DC, f1E0, save_requested;
} State;
extern State memcard_state;
extern void memcard_screen_set_state(s32);
/* Memory card screen handler: drops request bit 0x200 and, outside `is_online_game` mode with the card
   job idle, goes to state 3 when there is an error or card status and to state 1 otherwise. */
void memcard_screen_update_startup_check(void)
{
    memcard_request_flags &= ~0x200;
    if (!is_online_game && memcard_state.f1C4 == 2 && memcard_state.queued_state < 0) {
        if (memcard_state.error || (memcard_state.mode == 2 && memcard_state.flags)) {
            memcard_state.save_requested = 0;
            memcard_screen_set_state(3);
        } else {
            memcard_state.save_requested = 1;
            memcard_screen_set_state(1);
        }
    }
}
