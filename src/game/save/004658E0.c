#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 memcard_request_flags, is_online_game;
typedef struct {
    s32 f0, f4, mode, fC, flags;
    char pad[0x1B0];
    s32 f1C4, f1C8, f1CC, f1D0, f1D4, f1D8, f1DC, f1E0, f1E4;
} State;
extern State memcard_state;
extern void memcard_screen_set_state(s32);
/* Memory card screen handler: drops request bit 0x200 and, outside `is_online_game` mode with the card
   job idle, goes to state 3 when there is an error or card status and to state 1 otherwise. */
void func_004658E0(void)
{
    memcard_request_flags &= ~0x200;
    if (!is_online_game && memcard_state.f1C4 == 2 && memcard_state.f1CC < 0) {
        if (memcard_state.f1D4 || (memcard_state.mode == 2 && memcard_state.flags)) {
            memcard_state.f1E4 = 0;
            memcard_screen_set_state(3);
        } else {
            memcard_state.f1E4 = 1;
            memcard_screen_set_state(1);
        }
    }
}
