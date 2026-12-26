/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_set_interact_record(void *, s32, s32, s32, void *);
extern void moby_set_state(u8 *, s32, s32);

/* Initialize the three axes and switch to state 1. */
void func_L02_004D1318(u8 *arg0)
{
    vu0_q vec0;
    vu0_q vec1;
    vu0_q vec2;

    moby_set_interact_record(arg0, 2, 1, 1, NULL);
    vec0 = vu0_rotated_axis();
    vec1 = vu0_rotate_lanes(vec0);
    *(vu0_q *)(arg0 + 0xE0) = vec0;
    vec2 = vu0_rotate_lanes(vec1);
    *(vu0_q *)(arg0 + 0xD0) = vec1;
    *(vu0_q *)(arg0 + 0xC0) = vec2;
    moby_set_state(arg0, 1, -1);
}
