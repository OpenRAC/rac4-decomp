/* Not matching yet: SIZE ours 852 / disc 856 (tools/try_func.py func_L00_0060C000 --diff). Not part of the build. */
/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    vu0_q *basis;
    f32 alpha;
    f32 turn;
    f32 rate;
    f32 radius;
    f32 angle;
    Moby *moby;
    f32 pull;
} Vars;

typedef struct {
    u8 f0, f1, f2, f3;
    u32 color;
    u8 angle, f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern f32 func_00453B10(f32, f32);
extern f32 func_L00_005EAA08(vu0_q, vu0_q *, vu0_q, s32);

static __inline__ vu0_q zero_and_float(f32 y) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=&r"(a), "=&r"(b), "=r"(pair) : "r"(y), "r"(0));
    return pair;
}

static __inline__ vu0_q float_and_zero(f32 z) {
    vu0_q pair;
    s32 a, b;
    __asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!i"(0), "r,r"(z));
    return pair;
}

static __inline__ vu0_q axis_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

static __inline__ void turn_to(vu0_q *dst, vu0_q v, const vu0_q *m) {
    *dst = vu0_turn4(v, m);
}

static __inline__ void add_to(vu0_q *v, const vu0_q *b) {
    *v = vu0_add_xyz(*v, *b);
}

static __inline__ void sub_from(vu0_q *v, const vu0_q *b) {
    *v = vu0_sub_xyz(*v, *b);
}

/* Circles a joint of a moby in a shrinking orbit while pulled to it, fades in and out, and frees itself behind it. */
void func_L00_0060C000(Particle *p) {
    Vars *vars = &p->vars;

    if (vars->radius != 0.0f) {
        vu0_q m[4];
        vu0_q joint;
        s32 vf15;
        vu0_q *basis = vars->basis;

        m[0] = basis[0];
        m[1] = basis[1];
        m[2] = basis[2];
        m[3] = axis_w();
        {
            f32 sc[2];
            vu0_q orbit[1];
            vu0_q step;
            vu0_sin_cos(vars->angle, sc, vf15);
            turn_to(orbit, vu0_join(zero_and_float(sc[0] * vars->radius), float_and_zero(sc[1] * vars->radius)), m);
            sub_from(&p->position, orbit);
        vars->pull += 0.06001000106334686f;
        func_0046C978(vars->moby, 0, &joint);
            step = vu0_sub_xyz(joint, p->position);
            step = vu0_resize(step, vars->pull);
            p->position = vu0_add_xyz(p->position, step);
        }
        vars->angle = func_00453B10(vars->angle, 0.5235987901687622f);
        vars->radius *= 0.9f;
        {
            vu0_q offset, zw, orbit[1];
            {
                f32 sc[2], y, z;
                vu0_sin_cos(vars->angle, sc, vf15);
                z = sc[1] * vars->radius;
                y = sc[0] * vars->radius;
                offset = vu0_join(zero_and_float(y), float_and_zero(z));
            }
            turn_to(orbit, offset, m);
            add_to(&p->position, orbit);
        }
        if (func_L00_005EAA08(joint, &vars->moby->fC0, p->position, 1) > 0.0f) {
            func_00490AC8(p);
            return;
        }
    }
    vars->alpha += vars->rate * 0.011f;
    if (vars->alpha <= 0.0f || func_00453508(&p->life)) {
        func_00490AC8(p);
        return;
    }
    if (vars->alpha >= 1.0f) {
        vars->rate = -vars->rate;
        vars->alpha += vars->rate * 0.011f;
    }
    p->size += -2940.0f;
    p->color = (p->color & 0xFFFFFF) | ((s32)(vars->alpha * 255.0f) << 24);
    vars->turn += 0.006f;
    if (vars->turn > 1.0f) {
        vars->turn -= 1.0f;
    }
    p->angle = (s32)(vars->turn * 255.0f);
}
