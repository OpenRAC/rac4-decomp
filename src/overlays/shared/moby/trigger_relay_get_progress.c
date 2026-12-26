#include "common.h"
#include "names/levels.h"
/* Returns 1.0 when the object is in state 2, else 0.0. */
f32 trigger_relay_get_progress(void *moby) {
    f32 result;

    result = 0.0f;
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 2) {
        result = 1.0f;
    }
    return result;
}
