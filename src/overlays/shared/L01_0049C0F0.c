/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 index;
    u8 pad08[8];
    vu0_q normal;
    vu0_q points[1];
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
} Moby;

extern s32 D_00222B20[2];
extern void func_00474580(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern void func_L01_00552B30(void *, vu0_q, vu0_q, s32, s32, s32, s32, s32, f32, f32, f32);

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* A shot strikes something: hurts it, throws sparks to both sides of the surface and ends the shot's trail. */
void func_L01_0049C0F0(Moby *moby, Moby *target) {
    Vars *vars = moby->vars;

    func_00474580(target, moby->owner, 0x9800, moby->pos, vars->normal, 100.0f);
    func_L01_00552B30(D_00222B20, moby->pos, vars->normal, 0x20, 0, 0, 0, 0, 0.2f, 0.16666667f, 0.0f);
    func_L01_00552B30(D_00222B20, moby->pos, vu0_neg_xyz(vars->normal), 0x20, 0, 0, 0, 0, 0.2f, 0.16666667f, 0.0f);
    set_w(&vars->points[vars->index], vu0_w_bits(0x3F800000));
}
