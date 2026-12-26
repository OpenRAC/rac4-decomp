#include "common.h"
#include "names/levels.h"
s32 ring_target_init();                        /* extern */
s32 ring_target_move(void *);                  /* extern */
s32 ring_target_handle_hit(void *);                      /* extern */
s32 ring_target_break_ring(void *);                  /* extern */

/* Runs the setup in state 0, then the per-frame hit handling, and finishes the target when it
   reports done. */
void ring_target_update(void *moby) {
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 0) {
        ring_target_init();
    }
    ring_target_move(moby);
    if (ring_target_handle_hit(moby) != 0) {
        ring_target_break_ring(moby);
    }
}
