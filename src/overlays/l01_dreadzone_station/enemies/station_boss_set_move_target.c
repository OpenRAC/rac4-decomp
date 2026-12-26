/* cflags: @divpad -mvu0-use-vf0-vf5 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x720];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xD0 - 0xB0];
    vu0_q aim;
} Moby;

extern vu0_q station_boss_arena_center;
extern f32 rand_range_signed(f32, f32);
extern void vector_random_flat(vu0_q *, f32);

/* Sets the point the moby heads for: the origin, a point ahead along its aim or one around the origin. */
void station_boss_set_move_target(Moby *moby, s32 mode)
{
    Vars *vars = moby->vars;
    vu0_q spot;

    if (mode == 0) {
        vars->target = station_boss_arena_center;
    } else if (mode == 1) {
        vu0_q ahead = vu0_resize_at(&moby->aim, rand_range_signed(10.0f, 20.0f));

        spot = vu0_add_xyz(moby->pos, ahead);
        vars->target = spot;
    } else if (mode == 2) {
        vector_random_flat(&spot, 12.5f);
        spot = vu0_add_xyz(spot, station_boss_arena_center);
        vars->target = spot;
    }
}
