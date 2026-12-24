/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 spread;
    f32 pad;
    f32 sink;
    f32 gravity;
    f32 fade;
    f32 floor;
    f32 pad18;
    u8 state;
    u8 puff;
} Vars;

typedef struct {
    u8 f0, blend, texture, render;
    u32 color;
    u8 angle, kind;
    s16 life;
    u32 color2;
    vu0_q position;
    Vars vars;
} Particle;

extern vu0_q D_L00_0022C9C0;
extern u8 *D_00276774[];
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ void offset(vu0_q *dst, f32 x, f32 y) {
    *dst = vu0_add_xyz(*dst, vu0_pack(vu0_xy_floats(x, y), vu0_zw_const(0x3DCCCCCD)));
}

static __inline__ void flat_velocity(vu0_q *dst, f32 angle, f32 *pair) {
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0] * 0.033333335f;
    c = pair[1] * 0.033333335f;
    *dst = copy_xyz(*dst, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}

/* A piece of debris: changes colour, then drifts down to its floor making one puff, fades out and is freed. */
void func_L00_0061BA78(Particle *p) {
    Vars *vars = &p->vars;
    f32 scratch[4];
    vu0_q position, velocity;
    vu0_q v;
    u8 *puff;
    f32 heading, angle, rx, ry;
    s32 life, spin;

    func_004EDD90(&p->position, &p->position, 0);
    if (vars->state == 0) {
        p->color = func_00453C68(0x7F232323, 0x7F373737, (f32)p->life * vars->fade);
    } else if (vars->state == 1) {
        if (below(vars->floor, vec_z(p->position))) {
            v = *(vu0_q *)&vars->spread;
            p->position = vu0_add_xyz(p->position, v);
            v = vu0_sub_z(v, vu0_float_x(vec_w(v)));
            *(vu0_q *)&vars->spread = v;
        } else if (vars->puff) {
            heading = func_004539F0(vec_x(p->position) - vec_x(D_L00_0022C9C0), vec_y(p->position) - vec_y(D_L00_0022C9C0));
            func_00472630(1.0f, 2.0f);
            position = p->position;
            rx = func_00472630(0.0f, 0.15f);
            ry = func_00472630(0.0f, 0.15f);
            offset(&position, rx, ry);
            angle = func_00453B10(heading, func_00472630(0.0f, -6.2831855f));
            flat_velocity(&velocity, angle, scratch);
            life = func_00472590(10, 30);
            spin = func_00472590(-2, -4);
            puff = func_L00_00617B48(&position, &velocity, life, 0x202020, spin, 127, 0, 0, 189000.0f, 84000.0f, 0.0f);
            if (puff) {
                puff[2] = D_00276774[0][0];
                puff[3] = func_00472560(6) ? 72 : 68;
            }
            vars->puff = 0;
        }
    } else if (vars->state == 2) {
        p->color = func_00453C68(0x232323, 0x7F232323, (f32)p->life * vars->fade);
    }
    if (func_00453508(&p->life) && vars->state == 0) {
        vars->state = 1;
        p->life = 300;
    } else if (func_00453508(&p->life) && vars->state == 1) {
        vars->state = 2;
        p->life = 150;
        vars->fade = 1.0f / 150;
    } else if (func_00453508(&p->life) && vars->state == 2) {
        func_00490AC8(p);
    }
}
