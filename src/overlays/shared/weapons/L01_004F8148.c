/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
} Moby;

typedef struct {
    u8 pad00[8];
    f32 f8;
    u8 pad0C[8];
    f32 f14;
    f32 f18;
    u8 pad1C[0xC];
    f32 f28;
    u8 pad2C[0x22];
    u8 f4E;
    u8 pad4F[0x51];
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
} MissileVars;

extern void func_L01_004F7B70(MissileVars *, vu0_q *, vu0_q *, vu0_q *, f32, f32);
extern void func_L01_004F8348(Moby *, MissileVars *, s32, vu0_q);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* A yes or no in one byte. */
typedef struct {
    u8 on;
} Flag;

static __inline__ f32 distance(vu0_q b, vu0_q a) {
    return length(vu0_sub_xyz(a, b));
}

static __inline__ s32 beyond(vu0_q v, f32 limit) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    Flag far;

    saved[0] = sum;
    far.on = limit < vu0_read_x(sum);
    return far.on;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Moves an object's follower towards it: faster the further it is, and never further away than its reach. */
void func_L01_004F8148(Moby *moby, MissileVars *vars) {
    f32 rate;
    f32 gap;
    f32 pace;

    if (moby->f20 == 8 || moby->f20 == 9) {
        vars->fB0 = moby->f10;
        vars->fC0 = vars->fA0;
        vars->f4E = 1;
        return;
    }
    gap = distance(vars->fB0, moby->f10);
    pace = (1.0f - vars->f14) * vars->f18 * vars->f8;
    rate = gap / pace;
    if (rate > 1.0f) {
        rate -= 1.0f;
        rate = 1.0f - rate * rate;
        rate = smaller(rate, 1.5f);
    } else {
        rate = larger(rate, 0.1f);
    }
    func_L01_004F7B70(vars, &moby->f10, &vars->fB0, &vars->fC0, vars->f28, rate);
    func_L01_004F8348(moby, vars, 1, vars->fC0);
    if (moby->f20 == 5) {
        vu0_q way = vu0_sub_xyz(vars->fB0, moby->f10);
        f32 reach = vars->f8 * (1.0f - vars->f14);

        if (beyond(way, reach)) {
            way = vu0_resize_at_slot(&way, reach);
            vars->fB0 = vu0_add_xyz(moby->f10, way);
        }
    }
}
