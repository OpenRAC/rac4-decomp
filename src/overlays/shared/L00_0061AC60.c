/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
    s16 fade;
    u8 spin;
    u8 pad17[5];
    f32 phase;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 D_0021DDB8;
extern vu0_q D_0022C880[];
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453940(f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Drifts with its velocity, which slows down and is pulled down by the weight in its w, and sways along the camera's
 * side; it fades out at the end of its life and is freed then. */
void func_L00_0061AC60(Particle *p) {
    Vars *vars = &p->vars;

    func_004EDD90(&p->position, &p->position, 0);
    vars->velocity = vu0_scale_lit(vars->velocity, 0.9f);
    vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_w(vars->velocity)));
    p->position = vu0_add_xyz(p->position, p->vars.velocity);
    func_004EDD90(&p->position, &p->position, 0);
    if (D_0021DDB8 % 10 == 0) {
        vars->phase = func_00453B10(vars->phase, 1.0f);
        add_to(&vars->velocity, vu0_resize_at(&D_0022C880[0], func_00453940(vars->phase) * 0.0075f));
    }
    if (p->life < vars->fade) {
        p->color = (p->color & 0xFFFFFF) | ((s32)((f32)p->life / (f32)vars->fade * 128.0f) << 24);
    }
    p->angle += vars->spin;
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    }
}
