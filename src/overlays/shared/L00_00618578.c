/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q velocity;
    f32 ground;
    s16 fade;
    u8 spin;
    u8 pad17;
    f32 pad18;
    f32 sway;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern f32 func_00453B10(f32 angle, f32 step);
extern f32 func_00453940(f32 angle);
extern s32 func_00441088(vu0_q *from, vu0_q *to, s32 flags, void *moby, s32 mode);
extern f32 func_00473FE8(vu0_q position, s32, s32, f32, f32);
extern s32 func_00453508(s16 *timer);
extern void func_00490AC8(Particle *);
extern s32 D_0021DDB8;
extern vu0_q D_0022C880[];

typedef struct {
    u8 on;
} Flag;

/* 1 when the first height is under the second. */
static __inline__ u8 above(f32 low, f32 high) {
    Flag hit;

    hit.on = 1;
    if (!(low < high)) {
        hit.on = 0;
    }
    return hit.on;
}

/* A flake of ash: it drifts down, sways across the view while it is in the air, looks for the ground when it comes
 * near, and fades at the end of its life. */
void func_L00_00618578(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q below;
    vu0_q at, v, raw;

    v = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F666666));
    at = vu0_add_xyz(p->position, v);
    vars->velocity = v;
    raw = vu0_to_quad(at);
    p->position = raw;
    if (above(vars->ground + 0.25f, vec_z(raw))) {
        vars->velocity = vu0_sub_z(v, vu0_float_x(vec_w(v)));
        p->angle += vars->spin;
        if (D_0021DDB8 % 10 == 0) {
            f32 sway;
            vu0_q step;

            vars->sway = func_00453B10(vars->sway, 1.0f);
            sway = func_00453940(vars->sway) * 0.0075f;
            step = vu0_resize_at(&D_0022C880[0], sway);
            vars->velocity = vu0_add_xyz(vars->velocity, step);
        }
    } else {
        below = at;
        below = vu0_sub_z(below, vu0_const_x(0x3EB33333));
        if (func_00441088(&p->position, &below, 2, 0, 0) == 0) {
            vars->ground = func_00473FE8(p->position, 0, 0, 0.5f, 32.0f);
        }
    }
    if (p->life < vars->fade) {
        p->color = ((s32)((f32)p->life / (f32)vars->fade * 128.0f) << 24) | 0x50505;
    } else {
        p->color = 0x9F050505;
    }
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    }
}
