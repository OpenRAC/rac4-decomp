/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q velocity;
    f32 rise;
    s32 owner;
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

extern u8 *drifting_puff_particle_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern s32 random_next_int(void);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

static __inline__ vu0_q set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}
static __inline__ void set_polar(vu0_q *v, f32 angle, f32 length) {
    f32 r[2];
    s32 vf15;
    vu0_sin_cos(angle, r, vf15);
    *v = set_xyz(*v, vu0_pack(vu0_pair_floats(r[0] * length, r[1] * length), vu0_pair_const(0, 0)));
}
/* Spawns a grey puff drifting level in a random direction. */
Particle *particle_spawn_drifting_puff(vu0_q *position, s32 owner, s32 color, f32 size, f32 rise) {
    Particle *p = particle_alloc(0x2D);

    if (p != 0) {
        Vars *vars;
        f32 angle;
        f32 speed;

        p->position = *position;
        p->color = color == -1 ? ((rand_below(6) + 20) << 24) | 0x808080 : color;
        p->kind = 0x21;
        p->render = 0x48;
        p->blend = 1;
        vars = &p->vars;
        p->texture = *drifting_puff_particle_textures[0];
        p->angle = random_next_int();
        p->life = 4;
        p->size = size * 210000.0f;
        angle = rand_angle();
        speed = rand_range(0.0015f, 0.0025f);
        set_polar(&vars->velocity, angle, speed);
        vars->rise = rise;
        vars->owner = owner;
    }
    return p;
}
