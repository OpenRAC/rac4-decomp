/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    f32 angle;
    f32 spin;
    s32 timer;
    struct Moby *owner;
    u8 pad20[0x10];
} Spark;

typedef struct {
    u8 pad0[0x18];
    struct Moby *target;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x20];
    vu0_q front;
} Moby;

extern Spark area_fx_spirals[];
extern s32 timer_tick(s32 *);
extern f32 angle_add(f32, f32);
extern void area_fx_orbit_spark_add(Moby *, vu0_q *, s32);

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* v turned by quat. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, vu0_scale_root2(*quat));
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    spin_to(out, &in, &quat);
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void area_fx_orbit_sparks_update(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Draws and moves the sparks of an object: they circle around its direction and drift along it. */
void area_fx_orbit_sparks_update(Moby *moby) {
    Vars *vars = moby->vars;
    Spark *sparks = area_fx_spirals;
    s32 i;

    for (i = 0; i < 12; i++) {
        Spark *spark = &sparks[i];

        if (spark->owner == moby) {
            vu0_q front = unit_of(vars->target->front);
            vu0_q way;
            f32 part = (f32)spark->timer / 37.0f;
            vu0_q point;

            way = front;
            turn_about(&point, spark->position, way, spark->angle);
            area_fx_orbit_spark_add(moby, &point, part * 128.0f);
            spark->angle = angle_add(spark->angle, spark->spin);
            way = vu0_resize_copy(vu0_from_quad(front), 0.04f);
            spark->position = vu0_add_xyz(spark->position, way);
            if (timer_tick(&spark->timer)) {
                spark->owner = 0;
            }
        }
    }
}
