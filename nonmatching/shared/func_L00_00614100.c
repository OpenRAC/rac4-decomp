/* Not matching yet: SIZE ours 248 / disc 240 (tools/try_func.py func_L00_00614100 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    vu0_q velocity;
} Particle;

extern void func_00490AC8(Particle *);
extern vu0_q D_00222580[];

static __inline__ s32 below(f32 z, f32 limit) {
    s32 hit = 1;

    if (!(z < limit)) {
        hit = 0;
    }
    return (u8)hit;
}

/* Lets a particle fall with its own floor: freed when it is under it, otherwise moved by its velocity and the wind. */
void func_L00_00614100(Particle *p) {
    vu0_q v = p->velocity;
    vu0_q at = p->position;

    if (below(vec_z(at), vec_y(__builtin_pcpyud(v, v)))) {
        func_00490AC8(p);
    } else {
        vu0_q step = vu0_set_w(v, vu0_scalar(0));

        at = vu0_add_xyz(at, step);
        p->position = at;
        v = vu0_add_xyz(vu0_join(vu0_xy_zero(), vu0_pair_const(0xB911A2B4, 0)), v);
        p->velocity = v;
        at = vu0_add_xyz(at, D_00222580[0]);
        p->position = at;
        p->velocity = vu0_set_w(v, vu0_w_float(vec_w(v) + ((f32 *)D_00222580)[2]));
    }
}
