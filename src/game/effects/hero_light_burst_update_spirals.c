/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x2EF0];
    u8 *moby;
} Player;

typedef struct {
    u8 pad0[0x1C];
    Player *hero;
} LightBurstVars;

typedef struct {
    u8 pad0[0xAC];
    LightBurstVars *pvars;
} Moby;

typedef struct {
    vu0_q offset;
    f32 angle, angle_step;
    s32 frames_left;
    Moby *owner;
    vu0_q f20;
} RisingMark;

extern RisingMark hero_light_burst_spirals[12];
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void hero_light_burst_spawn_mote(Moby *, vu0_q *, s32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(s32 *);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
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

/* A quaternion times the root of 2, as the turn wants it. */
static __inline__ void root2_to(vu0_q *out, const vu0_q *quat) {
    *out = vu0_scale_root2(*quat);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    vu0_q q;

    root2_to(&q, quat);
    *out = vu0_spin_back(*v, q);
}

/* The quaternion of a turn about a unit axis. */
static __inline__ void unit_quat_to(vu0_q *quat, const vu0_q *unit, f32 angle) {
    vu0_q lanes, q;

    sin_cos_to(&lanes, angle * 0.5f);
    quat_to(&q, unit, &lanes);
    copy_to(quat, &q);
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

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void hero_light_burst_update_spirals(Moby *moby) __attribute__((register_precision(s3, 128)));

/* Moves and draws the rising marks of a moby, each turned around the up direction of its player. */
void hero_light_burst_update_spirals(Moby *moby) {
    LightBurstVars *vars = moby->pvars;
    RisingMark *marks = hero_light_burst_spirals;
    s32 i;

    for (i = 0; i < 12; i++) {
        RisingMark *mark = &marks[i];

        if (mark->owner == moby) {
            vu0_q up, turned;
            f32 t;

            up_vector_at((vu0_q *)(vars->hero->moby + 0x10), &up, 0);
            t = mark->frames_left / 37.0f;
            turn_about(&turned, mark->offset, up, mark->angle);
            hero_light_burst_spawn_mote(moby, &turned, t * 128.0f);
            mark->angle = angle_add(mark->angle, mark->angle_step);
            up = vu0_resize_copy(up, 0.04f);
            mark->offset = vu0_add_xyz(mark->offset, up);
            if (timer_tick(&mark->frames_left)) {
                mark->owner = NULL;
            }
        }
    }
}
