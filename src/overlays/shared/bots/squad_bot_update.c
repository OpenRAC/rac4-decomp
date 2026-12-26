/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 squad_bot_pre_update();
s32 squad_bot_run_order(s32);
s32 squad_bot_update_state(s32);
s32 squad_bot_update_common(s32);

/* Runs one frame of a squad bot when a shared check passes: its order, its state and a third
   update step. */
void squad_bot_update(s32 moby) {
    if (squad_bot_pre_update() != 0) {
        squad_bot_run_order(moby);
        squad_bot_update_state(moby);
        squad_bot_update_common(moby);
    }
}
