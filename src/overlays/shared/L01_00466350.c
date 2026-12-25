/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* The object at the other end; its third row points up. */
typedef struct {
    u8 pad00[0x40];
    vu0_q up;
} Source;

/* What the object keeps for itself: both ends of the bolt, each with the point it leaves from. */
typedef struct {
    Source *source;
    u8 pad04[0x70 - 0x04];
    vu0_q start;
    vu0_q before;
    u8 pad90[0xB0 - 0x90];
    vu0_q end;
    vu0_q behind;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* The clock that the pattern scrolls by. */
extern s32 game_frame_count;
extern s32 draw_camera;
extern s32 D_002239D0;

/* A sample of a table with that many entries. */
extern f32 func_L00_00695FD8(s32 *, s32, f32);
/* Draws one piece from its matrix, length, color and texture. */
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);
/* A point on the curve between two ends that leaves and meets them in two directions. */
extern void vector_cubic_interpolate(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The difference of two vectors. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q r;

    copy_to(&r, a);
    *out = vu0_sub_xyz(r, *b);
}

/* x, y and z times the x of another vector. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *v, const vu0_q *scale) {
    vu0_q r;

    copy_to(&r, v);
    *out = vu0_scale_xyz(r, *scale);
}

/* The cross product of two vectors, by address. */
static __inline__ void cross_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q left, right;

    copy_to(&left, a);
    copy_to(&right, b);
    *out = vu0_cross_xyz(right, left, right);
}

/* A vector times a number, by address. */
static __inline__ void scale_by_to(vu0_q *out, const vu0_q *v, f32 scale) {
    vu0_q x = vu0_float_x(scale);

    scale_to(out, v, &x);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    vu0_q out, r;

    cross_to(&r, &a, &b);
    copy_to(&out, &r);
    return out;
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q out;

    vu0_normalize(&v);
    copy_to(&out, &v);
    return out;
}

/* The way from one point to another. */
static __inline__ vu0_q difference(const vu0_q *to, const vu0_q *from) {
    vu0_q start = *from;
    vu0_q out;

    sub_to(&out, to, &start);
    return out;
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    vu0_q r, out;

    scale_by_to(&r, &v, scale);
    copy_to(&out, &r);
    return out;
}

/* Puts the cosine into w of a quaternion. */
static __inline__ void set_w_to(vu0_q *out, const vu0_q *v, const vu0_q *zero, const vu0_q *x) {
    *out = vu0_sub_y_w(*v, *zero, *x);
}

/* A quaternion times a number that is kept as its word. */
static __inline__ void by_word_to(vu0_q *out, const vu0_q *v, const s32 *word) {
    vu0_q r;

    copy_to(&r, v);
    *out = vu0_scale_by_word(r, *word);
}

/* A quaternion times the root of 2, as the turn wants it. */
static __inline__ void root2_to(vu0_q *out, const vu0_q *quat) {
    s32 word = vu0_root2_word();

    by_word_to(out, quat, &word);
}

/* A vector turned by a quaternion. */
static __inline__ void spin_to(vu0_q *out, const vu0_q *v, const vu0_q *quat) {
    *out = vu0_spin_back(*v, *quat);
}

/* A vector of zeros. */
static __inline__ void clear_to(vu0_q *out) {
    *out = vu0_clear_here();
}

/* The sine and the cosine of half an angle. */
static __inline__ void sin_cos_to(vu0_q *out, const f32 *angle) {
    s32 vf15;

    *out = vu0_c60_apart(*angle * 0.5f, vf15);
}

/* The quaternion of a turn about a unit axis, by address. */
static __inline__ void quat_to(vu0_q *out, const vu0_q *axis, const f32 *angle) {
    vu0_q lanes, v, zero;

    sin_cos_to(&lanes, angle);
    scale_to(&v, axis, &lanes);
    clear_to(&zero);
    set_w_to(out, &v, &zero, &lanes);
}

/* The quaternion of a turn about a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    vu0_q quat;

    quat_to(&quat, &axis, &angle);
    return quat;
}

/* A vector turned about a unit axis. */
static __inline__ vu0_q turned(vu0_q v, vu0_q axis, f32 angle) {
    vu0_q quat = axis_quat(axis, angle);
    vu0_q wide, r, out;

    root2_to(&wide, &quat);
    spin_to(&r, &v, &wide);
    copy_to(&out, &r);
    return out;
}

/* FAKEMATCH: the disc saves $s1, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_00466350(Moby *moby, vu0_q from, f32 size, f32 speed) __attribute__((register_precision(s1, 128)));

/* Draws a bolt of twelve pieces along a curve between two ends, each piece turned a little further than the one before. */
void func_L01_00466350(Moby *moby, vu0_q from, f32 size, f32 speed) {
    Vars *vars = moby->vars;
    vu0_q path[2];
    vu0_q m[4];
    vu0_q place, next;
    vu0_q *front, *side, *up;
    s32 n;
    s32 i;
    s32 count;
    f32 step, first, scroll;

    for (n = 1; n != -1; n--) {
    }
    path[0] = difference(&vars->start, &vars->before);
    path[1] = difference(&vars->end, &vars->behind);
    place = from;
    count = speed * 12.0f;
    step = 1.0f / (f32)count;
    first = step * size;
    scroll = (f32)(game_frame_count % 2000) / -2000.0f;
    vector_cubic_interpolate(&place, &vars->start, &vars->end, &path[0], &path[1], first);
    for (i = 0; i < 12; i++) {
        f32 t = step * (f32)(i + 1) + first;
        f32 width;
        s32 alpha;

        if (i < count - 1) {
            vector_cubic_interpolate(&next, &vars->start, &vars->end, &path[0], &path[1], t);
        } else {
            next = vars->end;
        }
        width = func_L00_00695FD8(&D_002239D0, 0x100, t * 0.06f + scroll) * 0.3f + 1.0f;
        if (t < 0.4f) {
            width *= t / 0.4f;
        }
        front = &m[2];
        *front = unit_of(difference(&next, &place));
        side = &m[1];
        *side = unit_of(turned(vars->source->up, m[2], first + first));
        up = &m[0];
        *up = scaled(unit_of(cross(m[2], m[1])), width);
        side = &m[1];
        *side = scaled(unit_of(cross(m[0], m[2])), width);
        m[2] = vu0_sub_xyz(next, place);
        m[3] = place;
        alpha = i == 0 ? (s32)(size * 128.0f) : 0x80;
        func_L00_005B7820(&draw_camera, m, 0x30, (alpha << 24) | 0x2040FF, 6, 0, 0.0f);
        place = next;
    }
}
