/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E0 - 0xB0];
    f32 height;
    u8 pad2E4[0x1E44 - 0x2E4];
    u16 counter;
} Obj;

extern vu0_q vector_random_between(f32, f32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_drifting_puff(vu0_q *, f32 *, s32, f32, f32);
extern s32 rand_below(s32);

/* Counts up, and once the count is over the threshold draws a small ripple near the object, at its own height, and starts
 * the count again at a random part of the period. */
void hero_spawn_water_ripple(Obj *obj, s32 period, s32 threshold) {
    obj->counter++;
    if ((s16)obj->counter > threshold) {
        vu0_q place;
        vu0_q offset;
        s32 start;

        offset = vector_random_between(-0.05f, 0.05f);
        place = vu0_add_xyz(obj->position, offset);
        place = vu0_set_z(place, vu0_load_x(obj->height));
        particle_spawn_drifting_puff(&place, 0, -1, rand_range(0.4f, 0.6f), 5250.0f);
        start = rand_below(period);
        /* FAKEMATCH: two equal arms, the test leaves no code. The disc loads the position before it moves the offset out of $v0: in sched2
         * both have priority 13, and the move wins by its dependents (one for each later call in the block). The block must
         * end in front of the store, which only a branch that jump2 removes after sched2 does. */
        if (period != 0) {
            obj->counter = start;
        } else {
            obj->counter = start;
        }
    }
}
