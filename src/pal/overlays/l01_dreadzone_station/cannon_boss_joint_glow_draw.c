/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* The frames until the effect starts again. */
s32 cannon_boss_joint_glow_timer = 0;

extern s32 D_00222C20[2];
extern s32 D_00223AD0[2];
extern u8 D_003AB7C0[];

extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    copy_to(out, v);
    vu0_normalize_slot(out);
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The sine and the cosine of an angle. */
static __inline__ void sin_cos_to(vu0_q *out, f32 angle) {
    s32 vf15;

    *out = vu0_c60_apart(angle, vf15);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* The same by value. */
static __inline__ vu0_q unit_quat(vu0_q unit, f32 angle) {
    vu0_q lanes, q;

    sin_cos_to(&lanes, angle * 0.5f);
    quat_to(&q, &unit, &lanes);
    return q;
}

/* The quaternion of a turn about a unit axis. */
static __inline__ void unit_quat_to(vu0_q *quat, const vu0_q *unit, f32 angle) {
    *quat = unit_quat(*unit, angle);
}

/* A vector scaled to length 1, by value. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    unit_to(&r, &v);
    return r;
}

/* The quaternion of a turn about an axis of any length. */
static __inline__ void axis_quat_to(vu0_q *quat, const vu0_q *axis, f32 angle) {
    vu0_q unit = unit_of(*axis);

    unit_quat_to(quat, &unit, angle);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat_to(&quat, &axis, angle);
    spin_to(out, &v, &quat);
}

/* A vector turned about the y axis. */
static __inline__ void turn_about_y(vu0_q *out, vu0_q v, f32 angle) {
    vu0_q xy = vu0_pair_const_q(0, 0x3F800000);
    vu0_q zw = vu0_pair_const_q(0, 0);

    turn_about(out, v, vu0_join(xy, zw), angle);
}

/* Moves a vector back by another one. */
static __inline__ void move_back(vu0_q *v, const vu0_q *by) {
    *v = vu0_sub_xyz(*v, *by);
}

/* Puts a spark at an offset from a place; it flies back to that place at a fiftieth of the way a frame. */
static __inline__ void start_spark(vu0_q *step, vu0_q *point, vu0_q offset, vu0_q at) {
    vu0_q way;

    copy_to(point, &offset);
    *point = vu0_add_xyz(*point, at);
    way = *point;
    move_back(&way, &at);
    *step = way;
    *step = vu0_scale_xyz(*step, vu0_lit_x(-0.02f));
}

/* FAKEMATCH: the disc saves $s1, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void cannon_boss_joint_glow_draw(vu0_q place, f32 scale) __attribute__((register_precision(s1, 128)));

/* Draws a glow at a place. In every fourth frame it also throws 20 sparks around it and draws a strip across it.
 * rim is read before it is set, as on the disc (the lqc2 from sp+0x60): only its w is left. */
void cannon_boss_joint_glow_draw(vu0_q place, f32 scale) {
    vu0_q step, point, rim;
    s32 i, j;

    step = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
    if (timer_tick_pal(&cannon_boss_joint_glow_timer)) {
        cannon_boss_joint_glow_timer = 0x12C;
    }
    if (cannon_boss_joint_glow_timer == cannon_boss_joint_glow_timer / 4 * 4) {
        for (i = 0; i < 20; i++) {
            f32 yaw = rand_int_pal(0, 0x168) * 0.017453292f;
            f32 pitch = rand_int_pal(0, 0x168) * 0.017453292f;
            vu0_q offset = vector_from_angles_pal(D_00223AD0, scale * 0.43f, yaw, pitch);

            start_spark(&step, &point, offset, place);
            func_L00_0061AB40(&point, &step, 8, 0x80404020, 0x23, 0x60, 0, scale * 0.3f * 210000.0f, scale * 0.1f * 210000.0f, 0.0f, 6);
        }
        {
            f32 pair[2];
            s32 vf15;
            f32 radius = scale * 0.2f;
            vu0_q lanes = vu0_call_c60(rand_range_pal(0.0f, 360.0f) * 0.017453292f, vf15);
            f32 x, y;

            pair[0] = vec_x(lanes);
            pair[1] = vec_x(__builtin_prot3w(lanes));
            y = pair[0] * radius;
            x = pair[1] * radius;
            rim = vu0_set_xyz(rim, vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
            turn_about_y(&rim, rim, rand_range_pal(0.0f, 360.0f) * 0.017453292f);
        }
        turn_about_y(&point, rim, 3.1415927f);
        {
            vu0_q at = place;

            rim = vu0_add_xyz(rim, at);
            point = vu0_add_xyz(point, at);
        }
        for (j = 0; j < 4; j++) {
            ribbon_moby_request_spawn(D_00222C20, &point, &rim, 2, 3, 1, D_003AB7C0, 0, 0, 0x7F7F2000);
        }
    }
    for (i = 0; i < 5; i++) {
        func_L00_0061AB40(&place, &step, 0x11, 0x80804020, 0x23, 0x60, 0, scale * 0.5f * 210000.0f, scale * 0.1f * 210000.0f, 0.0f, 2);
    }
}
