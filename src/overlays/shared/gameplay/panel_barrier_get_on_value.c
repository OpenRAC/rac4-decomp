#include "common.h"
#include "names/levels.h"
/* Returns 1.0 when the barrier is switched on, otherwise 0.0. */
f32 panel_barrier_get_on_value(void *moby) {
    f32 value;

    value = 0.0f;
    if ((*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x12)) == 1) {
        value = 1.0f;
    }
    return value;
}
