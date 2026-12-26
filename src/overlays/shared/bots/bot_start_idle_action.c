/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005E60A0(s32);
s32 moby_set_state_level(s32, s32, s32);

/* Puts the bot into state 4 or 5 depending on func_L00_005E60A0(6); the two states each play one
   idle action. */
void bot_start_idle_action(s32 moby) {
    if (func_L00_005E60A0(6) == 0) {
        moby_set_state_level(moby, 4, -1);
        return;
    }
    moby_set_state_level(moby, 5, -1);
}
