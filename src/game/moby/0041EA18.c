/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20[4];
    u8 pad60[0x1A80];
    s32 f1AE0;
    u8 pad1AE4[0xAE8];
    s32 f25CC;
} Player;

typedef struct {
    u8 pad0[0xF0];
    vu0_q fF0;
    vu0_q f100;
    vu0_q f110;
} Path;

typedef struct {
    Moby *f0;
    u8 pad4[8];
    Player *fC;
    u8 pad10[0x10];
    Moby *f20;
    u8 pad24[0xA];
    u8 f2E;
    u8 pad2F[0x11];
    vu0_q f40;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *vars;
};

extern vu0_q D_0021E4C0[];
vu0_q *D_0021E4D0 = D_0021E4C0;
extern void func_004E9498(Player *, vu0_q *, vu0_q *, s32, s32, f32, f32, f32, f32);
extern s32 func_004E9D60(f32, vu0_q *, vu0_q *, vu0_q *, vu0_q *, Moby *, s32, s32, Player *, Path *, s32, vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The squared distance of two points on the ground plane. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q zero = vu0_const_x(0);
    vu0_q gap;

    a = vu0_set_z(a, zero);
    b = vu0_set_z(b, zero);
    gap = vu0_sub_xyz(a, b);
    return dot(gap, gap);
}

/* A vector moved by the four rows of a matrix. */
static __inline__ vu0_q moved(vu0_q v, const vu0_q *m) {
    vu0_q result[1];

    result[0] = vu0_turn4(v, m);
    return result[0];
}

/* The step a follower takes this frame. */
vu0_q func_0041EA18(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *leader = vars->f0;
    Vars *leader_vars;
    vu0_q step;

    if (leader == 0) {
        return 0;
    }
    leader_vars = leader->vars;
    if (vars->fC->f25CC == 14) {
        f32 length;

        if (dot(leader_vars->f40, leader_vars->f40) < 0.004166667f) {
            step = vu0_resize_copy(vars->fC->f20[0], 0.125f);
        } else {
            step = vu0_scale_xyz(leader_vars->f40, vu0_const_x(0x40000000));
        }
        length = length_of(step);
        if (dot(vu0_scale_xyz(step, vu0_float_x(1.0f / length)), vars->fC->f20[0]) < 0.2f) {
            step = vu0_scale_xyz(moved(unit_of(*D_0021E4D0), vars->fC->f20), vu0_float_x(length));
        }
    } else {
        f32 speed = 6.5f;

        if (vars->fC->f1AE0 != 0) {
            speed = 12.0f;
        }
        func_004E9498(vars->fC, &step, &vars->f40, 0, 0, 0.00001f, speed, 0.10833334f, 0.0033333334f);
    }
    if (vars->f20 != 0) {
        Path *path = vars->f20->vars;

        vars->f2E = func_004E9D60(0.0033333334f, &vars->f40, &step, &path->fF0, &path->f100, moby, 0, 0, vars->fC, path, 15, &path->f110);
        if (ground_distance(path->fF0, leader->position) < 4.0f) {
            step = vu0_set_x(step, vu0_const_x(0));
            step = vu0_set_y(step, vu0_const_x(0));
            step = vu0_set_z(step, vu0_const_x(0x3DAAAAAB));
        }
    }
    return step;
}
