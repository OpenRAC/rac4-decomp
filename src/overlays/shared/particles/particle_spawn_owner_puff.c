/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    s32 owner;
    f32 size;
    f32 speed;
    s8 alpha;
    u8 mode;
    u8 flag;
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

extern u8 *owner_puff_particle_textures[];
extern s32 rand_below(s32);
extern Particle *particle_alloc(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Spawns a puff of an owner at position moving at velocity, with its colour, life, texture, size and speed. */
Particle *particle_spawn_owner_puff(s32 owner, vu0_q *position, vu0_q *velocity, s32 color, s32 life, s32 flag, s32 mode,
                            s32 texture, f32 width, f32 size, f32 speed) {
    u8 flagByte = flag;
    u8 image = texture;
    u8 modeByte = mode;
    Particle *p = particle_alloc(0x7C);

    if (p != 0) {
        Vars *vars;

        p->kind = 0x44;
        p->render = 0x48;
        p->blend = 0;
        p->angle = rand_below(0x100);
        p->size = size;
        p->texture = owner_puff_particle_textures[0][image];
        p->color = color;
        p->life = life;
        p->position = *position;
        vec_set_w(&p->position, 1.0f / (f32)life);
        vars = &p->vars;
        vars->owner = owner;
        vars->velocity = *velocity;
        vec_set_w(&vars->velocity, width);
        vars->size = size;
        vars->speed = speed;
        vars->alpha = color >> 24;
        vars->flag = flagByte;
        vars->mode = modeByte;
    }
    return p;
}
