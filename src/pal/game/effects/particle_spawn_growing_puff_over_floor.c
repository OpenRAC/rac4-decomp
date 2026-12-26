/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q velocity;
    f32 height;
    s16 half_life;
    s16 variant;
    f32 end_size;
    f32 turn;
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

extern u8 *D_00270BB0[];
extern Particle *particle_alloc(s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);

/* Spawns a puff of random size that moves at velocity, doubles in size and turns from a random angle. */
Particle *particle_spawn_growing_puff_over_floor(vu0_q *position, vu0_q *velocity, s32 life) {
    Particle *p = particle_alloc(0x66);

    if (p != 0) {
        Vars *vars = &p->vars;
        f32 fall;

        p->kind = 0x42;
        p->render = 0x44;
        p->blend = 0;
        p->texture = *D_00270BB0[0];
        p->size = rand_range_pal(0.03f, 0.175f) * 210000.0f;
        p->angle = rand_below_pal(255);
        p->life = (life * 5 + 2) / 6;
        p->position = *position;
        p->vars.velocity = *velocity;
        fall = rand_range_pal(4.6f, 8.6f) * 0.00040000002f;
        p->vars.velocity = vu0_set_w(p->vars.velocity, vu0_upper((u64)vu0_bits(fall) << 32));
        vars->end_size = p->size * 2.0f;
        vars->variant = rand_int_pal(0, 3);
        vars->half_life = (life / 2 * 5 + 2) / 6;
        vars->turn = rand_angle_pal();
        vars->height = collision_ground_height(p->position, 0, 0, 0.5f, 32.0f);
    }
    return p;
}
