/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q velocity;
    f32 rate;
    f32 end_size;
    u8 pad18[4];
    u8 phase;
    u8 alpha;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *tumbling_puff_second_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);

/* Spawns a slowly spinning puff: a random one of three textures and spin, a life of 100 to 120 scaled by 5/6, and the velocity
 * with a random fall rate in its w. */
Particle *particle_spawn_tumbling_puff_second_textures(vu0_q *position, vu0_q *velocity, s32 unused, u8 alpha, f32 size, f32 end_size) {
    Particle *p = particle_alloc(0x80);

    if (p != 0) {
        Vars *vars;
        s32 pick;
        f32 fall;

        p->blend = 0;
        p->kind = 0x42;
        p->render = 0x48;
        vars = &p->vars;
        pick = rand_int_pal(0, 3);
        if (pick == 0) {
            p->texture = tumbling_puff_second_particle_textures[0][0];
        } else if (pick == 1) {
            p->texture = tumbling_puff_second_particle_textures[0][1];
        } else if (pick >= 2) {
            p->texture = tumbling_puff_second_particle_textures[0][2];
        }
        p->size = size * 210000.0f;
        p->angle = rand_below_pal(255);
        p->life = (rand_int_pal(100, 120) * 5 + 2) / 6;
        vars->phase = 0;
        vars->rate = 1.0f / p->life;
        vars->end_size = end_size;
        vars->alpha = alpha;
        p->position = *position;
        vars->velocity = *velocity;
        fall = rand_range_pal(1.6f, 6.0f) * 0.00040000002f;
        vars->velocity = vu0_set_w(vars->velocity, vu0_upper((u64)vu0_bits(fall) << 32));
    }
    return p;
}
