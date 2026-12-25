/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
typedef struct {
    vu0_q centre;
    f32 f10;
} Orbit;
typedef struct {
    Orbit *f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 f14;
} Type2;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
    f32 fC;
    vu0_q f10;
    Type2 f20;
} Type1;
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern void particle_free(Type1 *);

/* Circles a particle round its centre while it changes size, and frees it at the end angle. */
void func_L00_006182F8(Type1 *particle) {
    Type2 *p = &particle->f20;
    vu0_q pos;
    s32 vf15;
    f32 sc[2];

    particle->f8 += p->f14;
    p->f8 = angle_add(p->f8, p->fC);
    particle->fC += p->f10;
    pos = particle->f10;
    vu0_sin_cos(p->f8, sc, vf15);
    pos = vu0_set_x(pos, vu0_float_x(vu0_lane_x(p->f0->centre) + p->f4 * sc[1]));
    particle->f10 = pos;
    pos = vu0_set_z(pos, vu0_float_x(vu0_lane_z(p->f0->centre) + p->f4 * sc[0]));
    particle->f10 = pos;
    if (angle_distance(p->f8, p->f0->f10) < __builtin_fabsf(p->fC + p->fC)) {
        particle_free(particle);
    }
}
