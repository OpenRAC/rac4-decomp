/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 end_color;
    s16 life;
    f32 growth;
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

extern u8 *growing_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 random_next_int(void);

/* Spawns a particle that starts at a fifth of its size and grows to it over its life. */
void particle_spawn_growing(vu0_q *position, vu0_q *velocity, s32 color, s32 end_color, s32 life, f32 size) {
    Particle *p = particle_alloc(0x16);

    if (p != 0) {
        Vars *vars;

        p->color = color;
        p->blend = 0;
        p->kind = 0x74;
        p->render = 0x44;
        p->size = size * 0.2f;
        p->angle = random_next_int();
        p->texture = *growing_particle_textures[0];
        vars = &p->vars;
        p->life = life;
        vars->life = life;
        vars->growth = (size - p->size) / life;
        vars->color = color;
        vars->end_color = end_color;
        p->vars.velocity = *velocity;
        p->position = *position;
        p->vars.velocity = vu0_set_w(p->vars.velocity, vu0_w_bits(0x3A020600));
    }
}
