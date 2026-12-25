/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u32 flags;
    u8 pad4[0x150 - 4];
    vu0_q velocity;
} Target;

typedef struct {
    u8 pad0[0x300];
    f32 yaw;
    f32 pitch;
    f32 lead;
    u8 pad30C[4];
    void *target;
    u8 pad314[0xC];
    s32 limited;
} Vars;

extern u32 D_00220620;
extern u32 D_00220628;
f32 D_002220B0 = -1.5707964f;
f32 D_002220B4 = -0.61086524f;
extern void func_0046C978(void *, s32, vu0_q *);
extern Target *func_005112C8(void *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);

/* The sum x + y + z of the squares of an offset. */
static __inline__ f32 square_length(vu0_q square, vu0_q weight) {
    vu0_q saved[1];

    saved[0] = vu0_sum_slot_xyz(square, weight, &saved[0]);
    return vu0_read_x(saved[0]);
}

/* The length of an offset, from its squares. */
static __inline__ f32 root_length(vu0_q square, vu0_q weight) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(square, weight, acc), saved));
}

/* The length of v in the plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The player that owns the object, 0 for none. */
static __inline__ Target *player_of(void *moby) {
    Target *object = func_005112C8(moby);
    Target *player = 0;

    if (object != 0) {
        player = ((object->flags & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

static __inline__ f32 least(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 most(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Aims a turret at where its target will be when the shot reaches it. */
void func_L01_004D5170(u8 *moby, Vars *vars) {
    vu0_q muzzle;
    vu0_q place;
    vu0_q spot;
    vu0_q way;
    Target *t;

    place = *(vu0_q *)vars->target;
    place = vu0_scale_xyz(place, vu0_const_x(0x3A800000));
    place = vu0_set_w(place, vu0_w_bits(0));
    func_0046C978(moby, 2, &muzzle);
    spot = place;
    t = player_of(vars->target);
    if (t) {
        vu0_q ones = vu0_ones();
        vu0_q square = vu0_square(vu0_sub_xyz(spot, muzzle));
        f32 speed = 23.0f;
        f32 rate;
        f32 time;

        if (square_length(square, ones) < 4.0f) {
            speed = 15.0f;
        }
        rate = 1.0f;
        speed += speed * vars->lead;
        time = root_length(square, ones) / (speed * 0.016666668f);
        way = t->velocity;
        way = vu0_scale_xyz(way, vu0_float_x(time));
        way = vu0_scale_xyz(way, vu0_float_x(rate));
        spot = vu0_add_xyz(place, way);
    }
    {
        vu0_q raw;
        f32 angle;
        f32 offset;

        raw = vu0_sub_xyz(spot, muzzle);
        way = vu0_from_quad(raw);
        angle = func_004539F0(vec_x(raw), vec_y(raw));
        offset = 0.0f;

        if (*(s16 *)(moby + 0xBC) == 0x1A63) {
            offset = 1.5707964f;
        }
        vars->yaw = func_00453B10(angle, offset);
        vars->pitch = -func_004539F0(flat_length(way), vec_z(raw));
    }
    if (vars->limited) {
        vars->pitch = most(least(vars->pitch, D_002220B4), D_002220B0);
    }
}
