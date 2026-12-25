/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q sphere;
} Target;

typedef struct {
    u32 handle;
    u8 pad4[0x14C];
    vu0_q velocity;
} Player;

typedef struct {
    u8 pad0[0xBC];
    s16 kind;
} Moby;

typedef struct {
    u8 pad0[0x300];
    f32 yaw;
    f32 pitch;
    f32 boost;
    u8 pad30C[4];
    Target *target;
    u8 pad314[0xC];
    s32 limited;
} Vars;

extern s32 D_00220C20;
extern u32 D_00220C28;
f32 D_L01_00222160 = -1.5707964f;
f32 D_L01_00222164 = -0.61086524f;

extern void func_0046D258(Moby *, s32, vu0_q *);
extern Player *func_005123A0(Target *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);

/* The object behind a target, if its handle belongs to the first pool. */
static __inline__ Player *first_pool_of(Target *target) {
    Player *player = func_005123A0(target);

    if (player && !((player->handle & D_00220C28) >> D_00220C20)) {
        return player;
    }
    return 0;
}

/* A value no less than low and no more than high. */
static __inline__ f32 limit(f32 value, f32 low, f32 high) {
    value = value > high ? high : value;
    return value < low ? low : value;
}

/* The square of the distance between two points. */
static __inline__ f32 distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q delta = vu0_sub_xyz(a, b);
    s32 acc;

    saved[1] = vu0_sqrt(vu0_sum_acc(vu0_mul(delta, delta), vu0_ones(), acc), saved);
    return vu0_read_x(saved[1]);
}

/* The place of a target in world units. */
static __inline__ void place_of(Target *target, vu0_q *place) {
    *place = target->sphere;
    *place = vu0_set_w(vu0_scale_xyz(*place, vu0_const_x(0x3A800000)), vu0_w_bits(0));
}

/* Aims at a target, ahead of a player who moves, and sets the yaw and the pitch. */
void func_L01_004D70E8(Moby *moby, Vars *vars) {
    vu0_q from, spot, aim, delta, flat;
    Player *player;
    f32 yaw, offset;

    place_of(vars->target, &spot);
    func_0046D258(moby, 2, &from);
    aim = spot;
    player = first_pool_of(vars->target);
    if (player) {
        f32 speed = 23.0f;
        f32 lead, time;

        if (distance_sq(aim, from) < 4.0f) {
            speed = 15.0f;
        }
        speed += speed * vars->boost;
        lead = 1.0f;
        time = distance(aim, from) / (speed * 0.020000001f);
        aim = vu0_add_xyz(spot, vu0_scale_xyz(vu0_scale_xyz(player->velocity, vu0_float_x(time)), vu0_float_x(lead)));
    }
    flat = vu0_sub_xyz(aim, from);
    delta = flat;
    yaw = func_00454208(vec_x(delta), vec_y(delta));
    offset = 0.0f;
    if (moby->kind == 0x1A63) {
        offset = 1.5707964f;
    }
    vars->yaw = func_00454328(yaw, offset);
    {
        vu0_q saved[2];

        flat = vu0_sum_xy(vu0_mul(flat, flat));
        saved[0] = flat;
        flat = vu0_root(flat);
        saved[1] = flat;
        vars->pitch = -func_00454208(vu0_read_x(flat), vec_z(delta));
    }
    if (vars->limited) {
        vars->pitch = limit(vars->pitch, D_L01_00222160, D_L01_00222164);
    }
}
