/* Not matching yet: BYTES 41/960 (tools/try_func.py func_L05_004D1A70 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    s32 f30;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

s32 D_0022202C = 0;
extern s32 D_0022014C;
extern s32 D_00222950[2];
extern s32 D_002237D0;

extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Moby *func_L05_004D1E30(vu0_q *, vu0_q *, s32, s32, s32);
extern void func_004EA8B0(s32);

/* The vector at length 1; a zero vector stays zero. */
static __inline__ void unit_vector(vu0_q *out, vu0_q v) {
    vu0_q saved[3];
    vu0_q weight, sum;
    s32 acc;
    vu0_q *unit;
    vu0_q r;

    weight = vu0_ones();
    saved[2] = v;
    sum = vu0_sum_acc(vu0_mul(v, v), weight, acc);
    unit = &saved[2];
    if (vu0_begin_normalize(sum, &saved[0])) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(*unit));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        saved[2] = saved[1] = zero;
    }
    *out = saved[2];
}

static __inline__ void cross(vu0_q *m) {
    m[1] = vu0_cross_xyz(m[0], m[2], m[0]);
}

static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn(*v, m);
}

/* Bursts a canister: two explosions, then a spray of small bombs in random directions around the up vector. */
void func_L05_004D1A70(Moby *moby) {
    Vector basis[3];
    vu0_q direction;
    Vars *vars = moby->vars;
    vu0_q *position;
    Moby *bomb;
    f32 strength;
    f32 heading;
    f32 elevation;
    f32 speed;
    s32 i;
    s32 j;

    func_004E1F90(0, 0, moby);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        func_0041B500(moby->position, 1, 14, 10, 15, 10, 20, 0, strength, 0.0f, 0.0f, 0.0f, 1, 0, 1, 0, 0, 0, 0,
                      D_0022014C, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, *(vu0_q *)D_00222950);
        strength += 0.3f;
    }
    position = &moby->position;
    func_004EA1C8(position, &basis[2].q, 0);
    unit_vector(&basis[0].q, vu0_from_quad(vu0_join(vu0_load_xy(basis[2].f[2], basis[2].f[2]), vu0_z_float_q(-(basis[2].f[0] + basis[2].f[1])))));
    cross(&basis[0].q);
    basis[0].f[3] = 0.0f;
    basis[1].f[3] = 0.0f;
    basis[2].f[3] = 0.0f;
    for (i = 0; i < D_0022202C; i++) {
        heading = func_00472690();
        if (vars->f2C != 0) {
            elevation = func_004725D8(0.69813168f, 1.30899692f);
            speed = func_004725D8(4.0f, 12.0f) * (1.0f / 60.0f);
        } else {
            elevation = func_004725D8(0.87266463f, 1.57079637f);
            speed = func_004725D8(4.0f, 9.0f) * (1.0f / 60.0f);
        }
        direction = vu0_from_quad(func_004FE850(&D_002237D0, speed, heading, elevation));
        direction = vu0_set_w(direction, vu0_w_bits(0));
        turn(&direction, &basis[0].q);
        bomb = func_L05_004D1E30(position, &direction, i, vars->f2C, 0);
        if (bomb != NULL) {
            bomb->parent = moby->parent;
        }
    }
    func_004EA8B0(vars->f30);
}
