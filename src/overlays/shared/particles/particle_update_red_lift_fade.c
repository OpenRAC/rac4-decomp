/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    vu0_q velocity;
    s32 alpha;
} Motion;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9[3];
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;
extern u32 color_mix(u32, u32, f32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void up_vector_on_magnetic_surface(s32, vu0_q *, vu0_q *);
extern void particle_free(Particle *);

/* Moves and shrinks the velocity, pushes it up or down by the red channel, fades and frees itself. */
void particle_update_red_lift_fade(Particle *p) {
    vu0_q up;
    Motion *m = &p->motion;
    s32 red;

    platform_carry_point(&p->position, &p->position, 0);
    if (--m->alpha < 0) {
        m->alpha = 0;
    }
    p->angle++;
    p->position = vu0_add_xyz(p->motion.velocity, p->position);
    p->size += 1575.0f;
    p->motion.velocity = vu0_scale_xyz(p->motion.velocity, vu0_const_x(0x3F7D70A4));
    up_vector_on_magnetic_surface(0, &p->position, &up);
    red = *(u8 *)&p->color;
    if (red < 0x20) {
        up = vu0_scale_xyz(up, vu0_const_x(0x3AC49BA6));
        m->velocity = vu0_add_xyz(m->velocity, up);
    } else {
        up = vu0_scale_xyz(up, vu0_const_x(0xBA449BA6));
        m->velocity = vu0_add_xyz(m->velocity, up);
    }
    p->color = color_mix(p->color & 0xFFFFFF, 0, 0.025f) | (m->alpha << 24);
    if (m->alpha == 0) {
        particle_free(p);
    }
}
