#include "common.h"
#include "names/levels.h"
/* Returns 1.0 when the moby is in state 2, else 0.0. */
f32 hazard_emitter_get_progress(void *moby) {
    f32 progress;

    progress = 0.0f;
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 2) {
        progress = 1.0f;
    }
    return progress;
}
