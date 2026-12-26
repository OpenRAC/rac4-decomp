/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Particle Particle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E0 - 0xB0];
    f32 height;
    u8 pad2E4[0x1E44 - 0x2E4];
    s16 timer;
} Hero;

extern vu0_q vector_random_between_ntsc(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern Particle *particle_spawn_drifting_puff(vu0_q *, s32, s32, f32, f32);

// Leaves a mark at the hero's ground height, up to 0.05 beside the hero, each
// time the timer passes limit; the timer then starts at a random value below
// base.
// Matching: `particle_spawn_drifting_puff` must be declared with its result. The result
// register then ends the dependences of the first call's result, and the load
// of hero->position comes before the transfer of offset.
void hero_spawn_water_ripple(Hero *hero, s32 base, s32 limit) {
    if (++hero->timer > limit) {
        vu0_q position;
        vu0_q offset = vector_random_between_ntsc(-0.05f, 0.05f);

        position = vu0_add_xyz(hero->position, offset);
        position = vu0_set_z(position, vu0_load_x(hero->height));
        particle_spawn_drifting_puff(&position, 0, -1, rand_range(0.4f, 0.6f), 5250.0f);
        hero->timer = rand_below(base);
    }
}
