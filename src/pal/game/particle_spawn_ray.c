/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q head;
    vu0_q tail;
} RayParticleVars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    s32 color2;
    vu0_q position;
    RayParticleVars vars;
} Particle;

extern u8 *ray_particle_textures[];
extern Particle *particle_alloc(s32);

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* v with 1 in its w lane. */
static __inline__ vu0_q vu0_set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Spawns a ray from head to tail for life frames: white at scale 1, else blue, its half width in the head's w. */
Particle *particle_spawn_ray(vu0_q *head, vu0_q *tail, s32 life, f32 scale) {
    Particle *p = particle_alloc(0x6F);

    if (p != 0) {
        if (scale != 1.0f) {
            p->color = 0x64FF2020;
        } else {
            p->color = 0x64FFFFFF;
        }
        p->color2 = p->color;
        p->kind = 0x22;
        p->render = 0x48;
        p->blend = 3;
        p->texture = *ray_particle_textures[0];
        p->vars.tail = *tail;
        vec_set_w(&p->vars.tail, scale);
        p->position = *head;
        vec_set_w(&p->position, scale * 0.013f);
        p->life = life;
        p->vars.head = vu0_set_w1(p->vars.head);
        p->angle = (u8)p->life - 12;
    }
    return p;
}
