/* Call the resident helper with fixed 1, 0 and forwarded argument. */
#include "common.h"
#include "names/levels.h"

s32 func_00626D50(s32, s32, s32);

/* Calls func_00626D50(1, 0, moby); the scoped rifle does this on weapon message 4. */
void scoped_rifle_play_release_sound(s32 moby) {
    func_00626D50(1, 0, moby);
}
