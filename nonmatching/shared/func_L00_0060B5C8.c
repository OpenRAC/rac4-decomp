/* Not matching yet: BYTES 56/864 (tools/try_func.py func_L00_0060B5C8 --diff). Not part of the build. */
/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    u32 color0;
    u32 color1;
    s16 life;
    s16 sheds;
    f32 size;
} Vars;

typedef struct {
    u8 f0, f1, f2, f3;
    u32 color;
    u8 f8, f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 D_0021E708[];
extern s32 D_0021DDB8;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern u32 func_L00_005E8EE8(u32, u32, f32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern void func_00491FC8(vu0_q *, vu0_q *, u32, u32, s32, s32, u8, u8, s32, f32);

static __inline__ vu0_q resize_copy(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, state;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = v;
    product = vu0_square(r);
    sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_slot_xyz(product, ones, &saved[0]);

    product = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = product;
    return vu0_read_x(product);
}

static __inline__ void add_to(vu0_q *v, vu0_q b) {
    *v = vu0_add_xyz(*v, b);
}

static __inline__ void scale_to(vu0_q *v, vu0_q scale) {
    *v = vu0_scale_xyz(*v, scale);
}

static __inline__ s32 differs(f32 *a, f32 b) {
    return *a != b;
}

/* Fades and falls, follows a moving surface, and throws off a small puff on odd frames or loses speed. */
void func_L00_0060B5C8(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q *position;
    f32 none = 0.0f;

    if (func_00453508(&p->life)) {
        func_00490AC8(p);
        return;
    }
    p->size = (f32)p->life * vars->size / (f32)vars->life;
    p->color = func_L00_005E8EE8(vars->color1, vars->color0, (f32)p->life / (f32)vars->life);
    p->position = vu0_add_xyz(p->position, vars->velocity);
    
    if (D_0021E708[0]) {
        vu0_q down = func_0047ACC0(p->position, 0);
        vars->velocity = vu0_add_xyz(vars->velocity, vu0_scale_xyz(down, vu0_float_x(vec_w(vars->velocity))));
    } else {
        vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_w(vars->velocity)));
    }
    position = &p->position;
    none = 0.0f;
    if (((f32 *)&p->position)[3] != none) {
        if (((f32 *)&p->position)[3] == 2.0f) {
            func_004EDD90(position, position, 0);
        }
        p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
    }
    if (vars->sheds && (D_0021DDB8 & 1)) {
        vu0_q velocity;
        f32 x, y, z, length, factor;
        x = func_004725D8(-1.0f, 1.0f);
        y = func_004725D8(-1.0f, 1.0f);
        z = func_004725D8(-1.0f, 1.0f);
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        length = length_xyz(vars->velocity);
        length *= func_004725D8(0.15f, 0.25f);
        velocity = resize_copy(velocity, length);
        velocity = vu0_add_xyz(velocity, vars->velocity);
        factor = func_004725D8(0.75f, 0.95f);
        velocity = vu0_scale_xyz(velocity, vu0_float_x(factor));
                func_00491FC8(position, &velocity, p->color, vars->color1, func_00472590(15, 30), 0, p->f2, p->f3,
                      (s32)((f32 *)&p->position)[3], p->size);
    } else {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F75C28F));
    }
}
