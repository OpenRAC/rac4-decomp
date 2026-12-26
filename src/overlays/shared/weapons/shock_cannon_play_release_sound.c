/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_0066D220(s32, s32, s32);

/* Calls func_L00_0066D220 with 4, 0 and the moby. */
void shock_cannon_play_release_sound(s32 moby) {
    func_L00_0066D220(4, 0, moby);
}
