#include "common.h"
#include "names/levels.h"
s32 panel_barrier_init();                        /* extern */

/* Switches the barrier on, setting it up first if it has not run yet. */
void panel_barrier_turn_on(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 0) {
        panel_barrier_init();
    }
    (*(s8 *)((u8 *)(vars) + 0x12)) = 1;
}
