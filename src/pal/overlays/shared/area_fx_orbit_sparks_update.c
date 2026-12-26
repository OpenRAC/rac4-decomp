/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q position;
    f32 angle;
    f32 step;
    s32 life;
    Moby *owner;
    vu0_q f20;
} Mark;

typedef struct {
    u8 pad0[0xD0];
    vu0_q axis;
} Vehicle;

typedef struct {
    u8 pad0[0x18];
    Vehicle *vehicle;
} Vars;

struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
};

extern Mark area_fx_spirals[12];

extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern void area_fx_orbit_spark_add(Moby *, vu0_q *, s32);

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
    vu0_q unit = unit_of(*axis);

    unit_quat_to(quat, &unit, angle);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat_to(&quat, &axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void area_fx_orbit_sparks_update(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Moves the marks of a moby along the axis of its vehicle, each turned around that axis, until their time is over. */
void area_fx_orbit_sparks_update(Moby *moby) {
    Vars *vars = moby->vars;
    Mark *marks = area_fx_spirals;
    s32 i;

    for (i = 0; i < 12; i++) {
        Mark *mark = &marks[i];

        if (mark->owner == moby) {
            vu0_q turned, step;
            vu0_q axis = unit_of(vars->vehicle->axis);
            f32 t = mark->life / 37.0f;

            step = axis;
            turn_about(&turned, mark->position, step, mark->angle);
            area_fx_orbit_spark_add(moby, &turned, t * 128.0f);
            mark->angle = angle_add_pal(mark->angle, mark->step);
            step = vu0_resize_copy(vu0_from_quad(axis), 0.04f);
            mark->position = vu0_add_xyz(mark->position, step);
            if (timer_tick_pal(&mark->life)) {
                mark->owner = NULL;
            }
        }
    }
}
