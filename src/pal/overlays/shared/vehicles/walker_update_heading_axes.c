/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    f32 (*heading)(void *);
} Methods;

typedef struct {
    u8 pad000[0x4C];
    Methods *methods;
    u8 pad050[0x3C0];
    vu0_q basis[3];
} Vehicle;

typedef struct {
    u8 pad00[0xB8];
    void *owner;
} Moby;

/* The basis of a level turn. */
static __inline__ void level_basis(vu0_q *m, f32 angle) {
    f32 r[2];
    s32 vf15;
    vu0_q xy, zw;

    vu0_sin_cos(angle, r, vf15);
    xy = vu0_quad_floats(r[1], r[0]);
    zw = vu0_pair_const_q(0, 0);
    m[0] = vu0_set_xyz(m[0], vu0_join(xy, zw));
    xy = vu0_xy_const(0, 0);
    zw = vu0_z_const(0x3F800000);
    m[2] = vu0_join(xy, zw);
    m[1] = vu0_cross_xyz(m[0], m[2], m[0]);
}

/* Sets up the basis of a level turn by the object's own heading. */
void walker_update_heading_axes(Moby *moby, Vehicle *v) {
    level_basis(v->basis, v->methods->heading(moby->owner));
}
