/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q position;
    f32 angle;
    f32 step;
    s32 life;
    Moby *owner;
    vu0_q f20;
} RisingMark;

extern RisingMark rising_marks[24];

extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern void moby_rising_mark_spawn(Moby *, vu0_q *, s32);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The sum of two vectors. */
static __inline__ void sum_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r = vu0_add_xyz(*a, *b);

    copy_to(out, &r);
}

/* The sum of two vectors, by value. */
static __inline__ vu0_q sum_of(vu0_q a, vu0_q b) {
    vu0_q r;

    sum_to(&r, &a, &b);
    return r;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ void unit_to(vu0_q *out, const vu0_q *v) {
    copy_to(out, v);
    vu0_normalize(out);
}

/* x, y and z times x. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *x) {
    *out = vu0_scale_xyz(*v, *x);
}

/* Puts the cosine into w. */
static __inline__ void set_w_to(vu0_q *quat, const vu0_q *v, const vu0_q *zero, const vu0_q *x) {
    *quat = vu0_sub_y_w(*v, *zero, *x);
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    vu0_q v, zero;

    scale_to(&v, unit, x);
    zero = vu0_clear();
    set_w_to(quat, &v, &zero, x);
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
    vu0_q unit;

    copy_to(&unit, axis);
    unit = unit_of(unit);
    unit_quat_to(quat, &unit, angle);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat_to(&quat, &axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void moby_rising_marks_update(Moby *moby) __attribute__((register_precision(s3, 128)));

/* Draws the rising marks of a moby, each turned around the up axis, and moves them until their time is over. */
void moby_rising_marks_update(Moby *moby) {
    vu0_q low = vu0_xy_const(0, 0);
    vu0_q high = vu0_z_const(0x3F800000);
    vu0_q up = vu0_join(low, high);
    RisingMark *marks = rising_marks;
    s32 i;

    for (i = 0; i < 24; i++) {
        RisingMark *mark = &marks[i];

        if (mark->owner == moby) {
            vu0_q turned;
            f32 t = mark->life / 37.0f;

            turn_about(&turned, mark->position, up, mark->angle);
            moby_rising_mark_spawn(moby, &turned, t * 128.0f);
            mark->angle = angle_add(mark->angle, mark->step);
            up = vu0_resize_at(&up, 0.04f);
            mark->position = sum_of(mark->position, up);
            if (timer_tick(&mark->life)) {
                mark->owner = NULL;
            }
        }
    }
}
