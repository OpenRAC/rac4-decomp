/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad[0x40];
    s32 level;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x32 - 0x20];
    u16 f32;
    u8 pad34[0x67 - 0x34];
    u8 timer;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    u8 fA;
    u8 life_frames;
} Smoke;

typedef struct {
    u8 pad0[8];
    u8 angle;
    u8 f9;
    s16 life;
    u8 padC[0x14];
    Smoke smoke;
} Particle;

extern s32 timer_tick_byte(u8 *);
extern s32 player_update_effect_detail_rating(s32);
extern s32 rand_below_pal(s32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, s32, vu0_q *, f32, s32, s32);

/* The second row of a matrix, scaled. */
static __inline__ void scale_second(vu0_q *out, const vu0_q *matrix, vu0_q scale)
{
    *out = vu0_scale_xyz(matrix[1], scale);
}

/* While a launcher's timer runs, counts it down and puffs smoke and flashes out of the muzzle; the higher its level, the
   more of them. */
void rocket_launcher_update_smoke(Moby *moby)
{
    Vars *vars = moby->vars;
    vu0_q position;
    Vector velocity;
    s32 count;
    s32 i;
    s32 j;
    s32 spin;
    s32 life;
    f32 size;

    if (moby->timer == 0) {
        return;
    }
    timer_tick_byte(&moby->timer);
    scale_second(&position, moby->basis, vu0_const_x(0x3DCCCCCD));
    position = vu0_add_xyz(position, moby->position);
    position = vu0_add_xyz(position, vu0_scale_xyz(moby->basis[0], vu0_const_x(0x3E8CCCCD)));
    scale_second(&velocity.q, moby->basis, vu0_const_x(0x3DF5C290));
    count = player_update_effect_detail_rating(vars->level) * 3 / 5 + 1;
    for (i = 0; i < count; i++) {
        Particle *particle;

        spin = rand_below_pal(16);
        if (rand_below_pal(2) != 0) {
            spin = -spin;
        }
        particle = particle_spawn_drifting_smoke(&position, 0.04f, 1.0f, 0.9f, spin, &velocity.q, 52500.0f, 0x7F204080, 0);
        if (particle != 0) {
            Smoke *smoke = &particle->smoke;

            particle->life = 7;
            particle->f9 = (((s16)moby->f32 >> 5) << 4) + 4;
            smoke->f4 = 2;
            smoke->fA = 0x7F;
            smoke->life_frames = particle->life;
        }
    }
    spin = 16;
    size = 15750.001f;
    life = 2;
    count = player_update_effect_detail_rating(vars->level) * 2 / 5 + 1;
    for (j = 0; j < count; j++) {
        Particle *particle = particle_spawn_drifting_smoke(&position, 0.02f, 1.0f, 1.0f, spin, &velocity.q, size, 0x7FFFFFFF, 0);

        if (particle != 0) {
            Smoke *smoke = &particle->smoke;

            particle->f9 = (((s16)moby->f32 >> 5) << 4) + 4;
            particle->life = life;
            particle->angle = rand_below_pal(0xFF);
            smoke->f4 = 2;
            smoke->fA = 0x7F;
            smoke->life_frames = particle->life;
        }
        spin = -spin;
        life <<= 1;
        size -= 3150.0f;
    }
}
