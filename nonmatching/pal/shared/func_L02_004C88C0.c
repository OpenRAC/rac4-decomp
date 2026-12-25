/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 54/944 (20 words differ).
 * Check: python3 tools/check_func.py --version pal func_L02_004C88C0 nonmatching/pal/shared/func_L02_004C88C0.c --diff */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 f20;
    u8 p21[0x32 - 0x21];
    s16 f32_;
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q f250;
} Vars;

typedef struct {
    u8 p0[0x170];
    Vars *vars;
} Vehicle;

typedef struct {
    u8 p0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    u8 p50[0x30];
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    f32 fB0;
    s32 fB4;
    u8 fB8;
    u8 fB9;
    u8 fBA;
    u8 fBB;
    u8 fBC;
    u8 pBD[3];
} Probe;

typedef struct {
    u8 p0[0x48];
    s32 f48;
    f32 f4C;
    u8 f50;
} Contact;

extern s32 D_L02_002226A8[2];
extern Probe D_L02_0039AC30[3];
extern Contact D_L02_0039AE70;

extern u32 func_00454480(u32, u32, f32);
extern s32 func_004535C0(void *, vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_004F9738(void);
extern s32 func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ f32 part_of(f32 value, f32 whole) {
    return value / whole;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_scheduled_xyz(vu0_mul(v, v), vu0_ones()), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void set_z_up(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static __inline__ void add_to(vu0_q *v, vu0_q way) {
    *v = vu0_add_xyz(*v, way);
}

static __inline__ void scale(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* A flat direction at a random angle, into x, y and z of v. */
static __inline__ void any_way(vu0_q *v) {
    f32 pair[2];
    s32 vf15;
    u64 zero;

    vu0_q lanes;

    lanes = vu0_call_c60(func_00472F70(), vf15);
    zero = vu0_pair_const(0, 0);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(pair[1], pair[0]), zero));
}

static __inline__ u32 with_alpha(u32 color, u32 alpha) {
    return (color & 0xFFFFFF) | alpha;
}

/* Dust under each probe of a vehicle that stands on level ground: along the ground, away from the wheel. */
void func_L02_004C88C0(Moby *moby, Vehicle *vehicle) {
    vu0_q position, way, tail, velocity;
    Vars *vars;
    Probe *probe;
    f32 speed;
    s32 i;

    if (moby->f20 != 4 || D_L02_0039AE70.f48 == 0) {
        return;
    }
    if (func_004535C0(&D_L02_002226A8, &moby->f10, moby->f32_, 3.0f) == -1) {
        return;
    }
    vars = vehicle->vars;
    func_004F9738();
    velocity = vu0_scale_lit(vars->f250, 0.5f);
    speed = part_of(length(vars->f250), 0.48000002f);
    speed = speed < 1.0f ? speed : 1.0f;
    speed = speed > 0.5f ? speed : 0.5f;
    probe = D_L02_0039AC30;
    for (i = 0; i < 3; i++, probe++) {
        if (probe->fB9) {
            f32 share = probe->fB0 - 0.4f;
            f32 range;
            f32 push;
            vu0_q fifth, up;
            u32 color;
            s32 life;

            range = 0.6f;
            share /= range;
            share = share < 0.8f ? share : 0.8f;
            share = share > 0.0f ? share : 0.0f;
            position = probe->fA0;
            set_z_up(&position, vu0_lit_x(0.15f));
            any_way(&way);
            fifth = vu0_lit_x(0.2f);
            up = probe->f40;
            up = vu0_scale_xyz(up, fifth);
            add_to(&way, up);
            scale(&way, vu0_lit_x(0.060000002f));
            push = dot(velocity, probe->f40);
            add_to(&way, vu0_sub_xyz(velocity, vu0_scale_xyz(probe->f40, vu0_float_x(push))));
            push = push < 0.0f ? -push : push;
            add_to(&way, vu0_scale_xyz(probe->f40, vu0_float_x(push)));
            tail = vu0_scale_xyz(way, fifth);
            share = 1.0f - share;
            share *= speed;
            color = func_00454480(0x8070787C, 0x6050585C, func_00472EB8(0.0f, 1.0f));
            color = func_00454480(with_alpha(color, 0xF), color, share);
            set_w(&way, vu0_w_bits(0x3F000000));
            set_w(&tail, vu0_w_bits(0x3F800000));
            life = func_00472E70(25, 33);
            func_L00_0060C1A0(&position, &way, &tail, color, with_alpha(color, 0xF), 2, life, 0, -1);
        }
    }
}
