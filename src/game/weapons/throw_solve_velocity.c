/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Hero Hero;

typedef struct {
    vu0_q r[3];
} Mat3;

typedef struct {
    u8 pad0[0x3C];
    s32 (*setState)(Hero *, s32, s32, s32, s32);
} HeroOps;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    Mat3 basis;
} Moby;

typedef struct {
    u8 pad0[0x390];
    vu0_q basis[3];
} Camera;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[8];
    vu0_q m20[3];
    u8 pad50[0x2F8 - 0x50];
    s16 h2F8;
    u8 pad2FA[0x590 - 0x2FA];
    Mat3 basis;
    u8 pad5C0[0x1AE0 - 0x5C0];
    s32 view_mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x2664 - 0x25D0];
    u8 item_switch_blocked;
    u8 pad2665[0x2CD0 - 0x2665];
    vu0_q eye;
    u8 pad2CE0[0x10];
    vu0_q aim[3];
    u8 pad2D20[0x2ECE - 0x2D20];
    u8 crouch_throwing;
    u8 pad2ECF;
    u8 crouch_kept;
    u8 pad2ED1[0x2EF0 - 0x2ED1];
    Moby *moby;
    u8 pad2EF4[8];
    Camera *camera;
};

extern s32 is_online_game;

extern vu0_q gravity_get_direction(vu0_q, s32);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern f32 math_ease_out_quad(f32);

/* The dot product of two directions; saved is the caller's slot for the sum and acc its variable for ACC. */
#define dot_in(a, b, saved, acc) vu0_read_x((saved)[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* The same with a slot of its own. */
static __inline__ f32 kept(vu0_q sum) {
    vu0_q saved[1];

    return vu0_read_x(saved[0] = sum);
}
#define dot_acc(a, b, acc) kept(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* The dot product of two directions. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    return vu0_read_x(saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc));
}

/* The length of a vector, with the caller's two slots. */
static __inline__ f32 length_in(vu0_q v, vu0_q *saved) {
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* A vector turned around. */
static __inline__ vu0_q reversed(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0xBF800000));
}

/* A copy of v resized to length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q out, r, product, sum;
    vu0_q saved[2];
    s32 nonzero, q;

    product = vu0_mul(v, v);
    sum = vu0_sum_own_ones(product);
    r = v;
    saved[0] = sum;
    nonzero = vu0_resize_test(length, sum, q);
    if (nonzero) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Whether the hero is throwing from the first person view. */
static __inline__ s32 is_aiming(Hero *hero) {
    s32 aiming = 0;

    if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing || hero->crouch_kept)
        aiming = 1;
    return aiming;
}

/* Works out the velocity of a thrown object. The point to hit is the target moby or, without one, a point between
 * nearest and farthest away along the hero's aim. velocity gets a level part of the given speed and the rise that makes
 * the arc under gravity come down on that point. */
void throw_solve_velocity(Hero *hero, vu0_q *velocity, vu0_q *origin, Moby *target, Moby *frame, f32 nearest, f32 farthest, f32 speed,
                   f32 gravity) {
    Mat3 basis;
    vu0_q pos;
    vu0_q down;
    vu0_q hit;
    vu0_q way;
    vu0_q rise;
    vu0_q part;
    f32 range;
    f32 time;
    f32 rate;
    f32 along;
    vu0_q drop;
    vu0_q pull;
    s32 acc;

    if (frame != 0) {
        pos = frame->pos;
        basis = frame->basis;
    } else {
        pos = hero->moby->pos;
        if (hero->view_mode != 0 && is_online_game != 1) {
            basis.r[0] = hero->camera->basis[0];
            basis.r[1] = hero->camera->basis[1];
            basis.r[2] = hero->camera->basis[2];
        } else {
            basis = hero->basis;
        }
    }
    *velocity = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    if (hero != 0 && hero->h2F8 != 0)
        down = reversed(hero->moby->basis.r[2]);
    else
        down = gravity_get_direction(pos, 0);
    range = farthest;
    if (target == 0) {
        if (hero->state == 1)
            hero->ops->setState(hero, 0x1D, 0, 0, 1);
        if ((u8)is_aiming(hero) && hero->item_switch_blocked == 0) {
            vu0_q turned[3];
            vu0_q turn[3];
            vu0_q saved[2];
            vu0_q up;
            vu0_q flat;
            vu0_q dir;
            vu0_q sight;
            vu0_q *aim;

            aim = &up;
            up = hero->aim[0];
            vu0_normalize_sum_in(aim, saved, vu0_sum_acc(vu0_mul(up, up), vu0_ones(), acc));
            dir = up;
            along = dot_in(dir, down, saved, acc);
            if (along < -0.933f) {
                *velocity = vu0_set_z(*velocity, vu0_const_x(0x3F66EB70));
                *velocity = vu0_set_x(*velocity, vu0_float_x(sqrt_asm(0.18634188f)));
                *velocity = vu0_turn(*velocity, hero->m20);
            } else {
                vu0_q x, y, z;
                vu0_q *to;
                vu0_q quat;
                vu0_q side;
                f32 half;
                f32 height;
                f32 t;

                part = vu0_scale_xyz(down, vu0_float_x(along));
                side = vu0_sub_xyz(dir, part);
                flat = side;
                aim = &flat;
                vu0_normalize_sum_in(aim, saved, vu0_sum_acc(vu0_square(flat), vu0_ones(), acc));
                side = flat;
                quat = vu0_cross_acc(dir, side, dir, acc);
                half = dot_in(dir, side, saved, acc) * 0.5f;
                quat = vu0_scale_xyz(quat, vu0_float_x(math_sin(half)));
                quat = vu0_set_w(quat, vu0_w_float(math_cos(half)));
                to = &sight;
                aim = hero->aim;
                x = aim[0];
                vu0_quat_rows_held(turn, quat, acc);
                y = aim[1];
                z = aim[2];
                turned[0] = vu0_turn_row(x, turn[0], turn[1], turn[2], acc);
                turned[1] = vu0_turn_row(y, turn[0], turn[1], turn[2], acc);
                turned[2] = vu0_turn_row(z, turn[0], turn[1], turn[2], acc);
                height = -dot_in(pos, down, saved, acc);
                sight = hero->aim[0];
                vu0_normalize_sum_in(to, saved, vu0_sum_acc(vu0_mul(sight, sight), vu0_ones(), acc));
                t = dot_in(down, sight, saved, acc);
                if (0.0f < t) {
                    vu0_q v;
                    f32 above;

                    side = hero->eye;
                    above = dot_in(down, side, saved, acc);
                    above = (above + height) / t;
                    v = vu0_scale_xyz(sight, vu0_float_x(above));
                    v = vu0_sub_xyz(vu0_sub_xyz(side, v), side);
                    along = dot_in(v, down, saved, acc);
                    part = vu0_scale_xyz(down, vu0_float_x(along));
                    v = vu0_sub_xyz(v, part);
                    range = length_in(v, saved);
                    if (farthest < range)
                        range = farthest;
                    else if (range < nearest)
                        range = nearest;
                } else {
                    range = farthest;
                }
                range = farthest * math_ease_out_quad(range / farthest);
                *velocity = vu0_turn(*velocity, turned);
            }
        } else {
            along = dot(basis.r[0], down);
            if (along < -0.933f) {
                *velocity = vu0_set_z(*velocity, vu0_const_x(0x3F66EB70));
                *velocity = vu0_set_x(*velocity, vu0_float_x(sqrt_asm(0.18634188f)));
                *velocity = vu0_turn(*velocity, hero->m20);
            } else
                *velocity = vu0_turn(*velocity, basis.r);
        }
        *velocity = vu0_resize_at(velocity, range);
        hit = vu0_add_xyz(*velocity, pos);
    } else {
        hit = target->pos;
    }
    way = vu0_sub_xyz(hit, *origin);
    along = dot_acc(way, down, acc);
    part = vu0_scale_xyz(down, vu0_float_x(along));
    part = vu0_sub_xyz(way, part);
    *velocity = resized(part, speed);
    time = length(part) / speed;
    rate = 1.0f / time;
    along = dot_acc(*origin, down, acc);
    rise = vu0_scale_xyz(down, vu0_float_x(along));
    along = dot_acc(hit, down, acc);
    drop = vu0_scale_xyz(down, vu0_float_x(along));
    pull = vu0_scale_xyz(down, vu0_float_x(gravity * (time * time) * 0.5f));
    rise = vu0_sub_xyz(rise, drop);
    rise = vu0_add_xyz(rise, pull);
    rise = reversed(rise);
    rise = vu0_scale_xyz(rise, vu0_float_x(rate));
    *velocity = vu0_add_xyz(*velocity, rise);
}
