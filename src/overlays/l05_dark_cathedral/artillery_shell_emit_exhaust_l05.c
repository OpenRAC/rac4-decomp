/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern void particle_spawn_jet_puff(void *, vu0_q *, vu0_q *, void *, s32);

/* Returns the vector with x replaced. */
static __inline__ vu0_q lx(vu0_q v, vu0_q x) { __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
/* Returns the vector with y replaced. */
static __inline__ vu0_q ly(vu0_q v, vu0_q x) { __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
/* Sets the x of a vector. */
static __inline__ void set_x(vu0_q *v, f32 f) { *v = lx(*v, vu0_float_x(f)); }
/* Sets the y of a vector. */
static __inline__ void set_y(vu0_q *v, f32 f) { *v = ly(*v, vu0_float_x(f)); }
/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 f) { *v = vu0_set_z(*v, vu0_float_x(f)); }

/* Emits one exhaust particle behind a flying shell, with a random velocity backwards. */
void artillery_shell_emit_exhaust_l05(u8 *shell, u8 *vars) {
    vu0_q position;
    vu0_q velocity;

    set_x(&velocity, rand_range(-1.0f, -0.9f) * *(f32 *)(vars + 8));
    set_y(&velocity, rand_range(-0.05f, 0.05f) * *(f32 *)(vars + 8));
    set_z(&velocity, rand_range(-0.05f, 0.05f) * *(f32 *)(vars + 8));
    position = vu0_sub_xyz(*(vu0_q *)(shell + 0x10), *(vu0_q *)(vars + 0x10));
    particle_spawn_jet_puff(shell, &position, &velocity, vars + 0x30, 1);
}
