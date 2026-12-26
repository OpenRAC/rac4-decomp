/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_update_bounds(void *);

/* Sets the length of a vector in place. */
static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* Gives an object the rest of its step as velocity and moves it in front of its owner. */
void door_flat_part_move(u8 *moby, u8 *owner, f32 speed) {
    f32 rest;
    f32 time = 12.0f;

    speed *= 0.428f;
    rest = 7.0f - speed;
    rest = rest > 0.0f ? rest : 0.0f;
    set_length((vu0_q *)(moby + 0xD0), rest / time);
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(owner + 0x10), vu0_scale_f(*(vu0_q *)(owner + 0xC0), speed + rest * 0.5f));
    *(vu0_q *)(moby + 0x10) = vu0_add_zf(*(vu0_q *)(moby + 0x10), 0x40C00000);
    moby_update_bounds(moby);
}
