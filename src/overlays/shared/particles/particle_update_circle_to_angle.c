/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    vu0_q centre;
    f32 end_angle;
} CircleCentre;
typedef struct {
    CircleCentre *orbit;
    f32 radius;
    f32 angle;
    f32 angle_step;
    f32 f10;
    u8 f14;
} CircleData;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
    f32 fC;
    vu0_q f10;
    CircleData f20;
} CirclingParticle;
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern void particle_free(CirclingParticle *);

/* Circles a particle round its centre while it changes size, and frees it at the end angle. */
void particle_update_circle_to_angle(CirclingParticle *particle) {
    CircleData *p = &particle->f20;
    vu0_q pos;
    s32 vf15;
    f32 sc[2];

    particle->f8 += p->f14;
    p->angle = angle_add(p->angle, p->angle_step);
    particle->fC += p->f10;
    pos = particle->f10;
    vu0_sin_cos(p->angle, sc, vf15);
    pos = vu0_set_x(pos, vu0_float_x(vu0_lane_x(p->orbit->centre) + p->radius * sc[1]));
    particle->f10 = pos;
    pos = vu0_set_z(pos, vu0_float_x(vu0_lane_z(p->orbit->centre) + p->radius * sc[0]));
    particle->f10 = pos;
    if (angle_distance(p->angle, p->orbit->end_angle) < __builtin_fabsf(p->angle_step + p->angle_step)) {
        particle_free(particle);
    }
}
