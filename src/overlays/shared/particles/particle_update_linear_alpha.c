/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick(void *);
extern void particle_free(void *);

// Adds the vector at +0x20 into the vector at +0x10 (xyz lanes, w kept), folds the product of the
// words at +0x38 and +0x30 divided by the word at +0x34 into the top byte of +0x4, then updates the
// block at +0x30 with `timer_tick`; on success calls `particle_free` on the whole block.
void particle_update_linear_alpha(u8 *arg0) {
    s32 *timer = (s32 *)(arg0 + 0x20);
    vu0_q *offset = (vu0_q *)(arg0 + 0x10);
    vu0_q step = *(vu0_q *)(arg0 + 0x20);
    vu0_q sum;
    s32 color;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "0"(*offset), "j"(step));
    *offset = sum;

    color = *(s32 *)(arg0 + 4) & 0xFFFFFF;
    color += ((timer[6] * timer[4]) / timer[5]) << 24;
    *(s32 *)(arg0 + 4) = color;
    if (timer_tick(timer + 4) != 0) {
        particle_free(arg0);
    }
}
