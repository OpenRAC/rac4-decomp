/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1B4];
    f32 heading;
    u8 pad1B8[0x158];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xF0];
    vu0_q position;
} Player;

extern Player *D_0021E808;
extern s32 func_L01_005A2F40(Moby *, vu0_q *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* How far along b the point a lies. */
static __inline__ f32 along(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    f32 part;
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    part = vu0_read_x(saved[0]);
    saved[0] = vu0_sum_acc(vu0_mul(b, b), vu0_ones(), acc);
    return ratio(part, vu0_read_x(saved[0]));
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The distance of a point from the line through two others. */
static __inline__ f32 distance_to_line(const vu0_q *point, const vu0_q *from, const vu0_q *to) {
    vu0_q line = vu0_sub_xyz(*from, *to);

    line = vu0_scale_xyz(line, vu0_float_x(along(vu0_sub_xyz(*point, *to), line)));
    return distance(*point, vu0_add_xyz(*to, line));
}

/* The point halfway between two others. */
static __inline__ void halfway(vu0_q *out, const vu0_q *from, const vu0_q *to) {
    vu0_q way = vu0_scale_xyz(vu0_sub_xyz(*to, *from), vu0_const_x(0x3F000000));

    *out = vu0_add_xyz(*from, way);
}

/* Whether an object faces its target and may shoot: the line of fire keeps away from the player and nothing is in the way. */
s32 func_L01_004A4C48(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q middle;
    f32 away;

    if (func_L01_005A2F40(moby, &vars->target) == 0) {
        return 0;
    }
    if (func_00453BF8(func_004539F0(vec_x(vars->target) - vec_x(moby->position), vec_y(vars->target) - vec_y(moby->position)),
                      vars->heading) > 0.17453292f) {
        return 0;
    }
    func_0046C978(moby, 0, &muzzle);
    halfway(&middle, &muzzle, &vars->target);
    away = distance_to_line(&D_0021E808->position, &muzzle, &vars->target);
    if (away > 1.0f) {
        return func_00441088(&muzzle, &middle, 2, NULL, 0) == 0;
    }
    return 0;
}
