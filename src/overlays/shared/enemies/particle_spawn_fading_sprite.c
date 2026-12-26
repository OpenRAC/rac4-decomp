/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 start_size;
    f32 end_size;
    s32 color;
    s32 end_color;
    f32 rate;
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

extern u8 *fading_sprite_particle_texture[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);

/* Spawns a sprite a little above position that goes from one size and colour to another over its life. */
Particle *particle_spawn_fading_sprite(vu0_q *position, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    Particle *p = particle_alloc(0x34);

    if (p != 0) {
        Vars *vars;

        p->position = *position;
        p->position = vu0_add_z(p->position, vu0_const_x(0x3D4CCCCD));
        p->color = color;
        vars = &p->vars;
        p->render = 0x44;
        p->kind = 0x22;
        p->blend = 1;
        p->texture = *fading_sprite_particle_texture[0];
        p->life = life;
        p->size = size * 210000.0f;
        p->angle = rand_below(0xFF);
        vars->color = color;
        vars->end_color = end_color;
        p->vars.start_size = size;
        vars->end_size = end_size;
        vars->rate = 1.0f / (f32)life;
    }
    return p;
}
