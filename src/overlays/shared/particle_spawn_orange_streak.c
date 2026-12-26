/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q half;
    vu0_q end;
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

extern u8 *orange_streak_particle_texture[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);

/* Spawns a flickering orange streak from one point to another. */
Particle *particle_spawn_orange_streak(vu0_q *position, vu0_q *end) {
    Particle *p = particle_alloc(0x13);

    if (p != 0) {
        s32 color = (rand_below(6) * 6 + 0x40) | 0x78404000;

        p->kind = 0x22;
        p->render = 0x48;
        p->blend = 3;
        p->color = color;
        *(s32 *)&p->size = color;
        p->texture = *orange_streak_particle_texture[0];
        p->position = *position;
        p->vars.end = *end;
        p->vars.half = vu0_sub_xyz(*position, p->vars.end);
        p->vars.half = vu0_sub_xyz(p->vars.half, p->vars.end);
        p->vars.end = vu0_set_w(p->vars.end, vu0_w_bits(0x40C00000));
        p->position = vu0_set_w(p->position, vu0_w_bits(0x3DB851EC));
        p->vars.half = vu0_set_w(p->vars.half, vu0_w_bits(0x3F000000));
    }
    return p;
}
