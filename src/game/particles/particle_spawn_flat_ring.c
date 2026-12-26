/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 start_size;
    f32 end_size;
    s16 life;
    u8 mode;
    u8 alpha;
    f32 velocity[3];
    f32 spin;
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

extern u8 *flat_ring_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns a flat ring a little above position that grows from one size to another, turned by turn_mode; count is in its
 * position's w. */
Particle *particle_spawn_flat_ring(vu0_q *position, s32 life, s32 color, s32 turn_mode, s32 mode, vu0_q velocity, s32 count,
                        f32 start_size, f32 end_size, f32 spin) {
    Particle *p = particle_alloc(0x35);

    if (p != 0) {
        Vars *vars = &p->vars;

        p->position = *position;
        p->color = color;
        p->position = vu0_add_z(p->position, vu0_const_x(0x3D4CCCCD));
        vec_set_w(&p->position, (f32)count);
        p->render = 0x48;
        p->kind = 0x20;
        p->blend = 0;
        p->texture = *flat_ring_particle_textures[0];
        p->life = life;
        p->size = start_size * 210000.0f;
        if (turn_mode == 0) {
            p->angle = 0;
        } else if (turn_mode == 1) {
            p->angle = 0x20;
        } else {
            p->angle = rand_below(255);
        }
        vars->start_size = p->size;
        vars->life = life;
        vars->end_size = end_size * 210000.0f;
        vars->mode = mode;
        vars->alpha = color >> 24;
        vars->spin = spin;
        vec_unpack(vars->velocity, velocity);
    }
    return p;
}
