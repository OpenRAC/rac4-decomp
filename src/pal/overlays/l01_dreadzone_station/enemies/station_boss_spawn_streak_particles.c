/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;

extern void vector_random_in_shell(vu0_q *, f32, f32);
extern void particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);

/* Spawn two particles just above the moby, each with a random direction. */
void station_boss_spawn_streak_particles(Moby *moby) {
    vu0_q at;
    vu0_q speed;
    s32 i;
    vu0_q half;

    half = vu0_const_x(0x3F000000);
    for (i = 0; i < 2; i++) {
        vector_random_in_shell(&at, 3.0f, 3.0f);
        speed = vu0_resize_copy(at, -0.060000002f);
        at = vu0_add_z(at, half);
        at = vu0_add_xyz(at, moby->pos);
        particle_spawn_white_streak(&at, &speed, 0x25, 0.0f);
    }
}
