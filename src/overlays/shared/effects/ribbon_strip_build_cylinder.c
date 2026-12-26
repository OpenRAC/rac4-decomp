/* cflags: @stackargs @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q axes[3];
    vu0_q center;
    vu0_q inverse[3];
    vu0_q turn;
} Cuboid;

typedef struct {
    u8 pad00[0x20];
    u8 pad20[0x20];
    s32 *cuboids;
} Arena;

typedef struct {
    u8 pad00[0x54];
    s32 arena;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

Moby *weather_controller_moby = 0;
extern s32 weather_opening_indices[];
extern u8 *level_areas;
extern Cuboid *level_cuboids;

/* A vector of two halves of two words each. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ s32 lower(s32 a, s32 b) {
    return a < b ? a : b;
}

/* The square of a vector's length on the plane. */
static __inline__ f32 square_xy(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* vu0_unit_xy with its steps in another order. */
static __inline__ void unit_xy(vu0_q *v) {
    vu0_q saved[2], sum;
    s32 bits;
    register s32 q __asm__("$0"); /* FAKEMATCH: stands for Q, as in vu0_normalize_r: an insn that sets $0 makes alias.c take the stack arguments and the locals to overlap. */

    sum = vu0_sum_xy(vu0_mul(*v, *v));
    __asm__("vrsqrt Q, $vf0w, %1x" : "=r"(q) : "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *v;
        __asm__("vmulq.xy %0, %0, Q" : "+j"(r), "=r"(q) : "r"(q));
        *v = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(zero));
        *v = saved[1] = zero;
    }
}

/* A vector pulled back to length 1 on the plane when it is longer. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    unit_xy(unit);
    return vu0_set_zw(r, v);
}

static __inline__ vu0_q clamp_xy(vu0_q v) {
    vu0_q r;

    if (square_xy(v) <= 1.0f) {
        r = v;
    } else {
        r = unit_of(v);
    }
    return r;
}

static __inline__ void turn_to(vu0_q *out, const vu0_q *v, vu0_q x, vu0_q y, vu0_q z, vu0_q origin) {
    s32 acc;

    *out = vu0_turn_point_acc(*v, x, y, z, origin, acc);
}

static __inline__ void subp(vu0_q *v, vu0_q b) {
    *v = vu0_sub_xyz(*v, b);
}

static __inline__ void set_x(vu0_q *v, vu0_q x) {
    *v = vu0_set_x(*v, x);
}

static __inline__ void put_y(vu0_q *v, vu0_q y) {
    *v = vu0_copy_y(*v, y);
}

static __inline__ void put(vu0_q *out, vu0_q v) {
    *out = v;
}

/* vu0_turn_acc whose last step gives ACC on, so the next turn waits for it. */
#define turn_on(v, m, acc)                                                                \
    __extension__({                                                                       \
        vu0_q v_ = (v), r_;                                                               \
        const vu0_q *m_ = (m);                                                            \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_));            \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_)); \
        __asm__("vmaddw.xyzw %0, $vf0, %3w" : "=&j"(r_), "=l"(acc) : "1"(acc), "j"(v_));  \
        r_;                                                                               \
    })

void ribbon_strip_build_cylinder(s32 index, vu0_q pos, vu0_q side, vu0_q along, s32 n, s32 total, s32 start, s32 max, s32 *outCount, vu0_q *buf) STACK_ARGS;

/* Writes the point pairs of a ribbon strip along the inside of a cylinder, alternating the sweep direction per row. */
void ribbon_strip_build_cylinder(s32 index, vu0_q start_pos, vu0_q width_vector, vu0_q length_vector, s32 n, s32 total, s32 start, s32 max, s32 *out_count, vu0_q *points) {
    vu0_q m[3];
    Cuboid *cuboid;
    vu0_q one, half, top, word, ones, to, step_x, start_v, dq, from_xy, to_xy, turned, to_turned, offset, corner, from, v, a, b, step, cross, low, high, d, q, w;
    vu0_q *p;
    vu0_q none = vu0_pair_const_q(0, 0);
    f32 dx, dy, dir_x, dir_y, edge;
    s32 count, i, j, acc;

    cuboid = &level_cuboids[*(s32 *)((weather_opening_indices[index] << 2) + *(s32 *)(level_areas + weather_controller_moby->vars->arena * 0x30 + 0x40))];
    a = join(none, none);
    step = a;
    word = vu0_pair_const_q(0, 0xBF800000);
    low = join(word, none);
    dy = 2.0f / n;
    one = vu0_const_x(0x3F800000);
    offset = vu0_scale_xyz(cuboid->axes[0], one);
    corner = vu0_add_xyz(cuboid->center, offset);
    dx = 2.0f / total;
    from = vu0_sub_xyz(start_pos, corner);
    to = vu0_add_xyz(from, width_vector);
    to = vu0_add_xyz(to, length_vector);
    turned = turn_on(from, cuboid->inverse, acc);
    from_xy = vu0_quad_floats(vec_z(turned), vec_y(turned));
    from = join(from_xy, none);
    to_turned = vu0_turn_acc(to, cuboid->inverse, acc);
    to_xy = vu0_quad_floats(vec_z(to_turned), vec_y(to_turned));
    to = join(to_xy, none);
    half = vu0_const_x(0x3F000000);
    d = vu0_sub_xyz(from, to);
    d = vu0_scale_xyz(d, half);
    m[0] = cuboid->axes[2];
    m[1] = cuboid->axes[1];
    m[2] = cuboid->axes[0];
    dq = d;
    dir_x = vec_x(dq);
    dx *= dir_x;
    ones = vu0_pair_const_q(0x3F800000, 0x3F800000);
    start_v = join(none, ones);
    put_y(&low, to);
    v = vu0_copy_y(start_v, low);
    step_x = vu0_float_x(dx);
    set_x(&step, step_x);
    dir_y = vec_y(dq);
    dy *= dir_y;
    edge = vec_x(from) - vu0_read_x(step) * start;
    __asm__("" : "=f"(edge) : "0"(edge)); /* FAKEMATCH: a copy that leaves no code: sched1 starts the chain behind it one cycle later. */
    __asm__("" : "=f"(edge) : "0"(edge)); /* FAKEMATCH: the same once more: with one, cross's pair stands beside the first clamp's read and takes its $v1. */
    word = vu0_float_x(edge);
    set_x(&a, word);
    put(&cross, join(vu0_zero_and_y(dy), none));
    top = vu0_pair_const_q(0, 0x3F800000);
    __asm__("" : "=r"(top) : "0"(top)); /* FAKEMATCH: a copy that leaves no code: sched1 issues the pair before total - start and the copy of max. */
    high = join(top, none);
    put_y(&high, from);
    count = lower(total - start, max);
    b = a;
    subp(&b, step);
    v = vu0_copy_x(v, a);
    p = points;
    q = clamp_xy(v);
    turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
    p++;
    i = 0;
    while (i < count) {
        v = vu0_copy_y(v, low);
        v = vu0_copy_x(v, b);
        q = clamp_xy(v);
        turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
        p++;
        for (j = 0; j < n; j++) {
            v = vu0_add_xyz(v, cross);
            v = vu0_copy_x(v, a);
            w = v;
            v = clamp_xy(v);
            q = v;
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            v = vu0_copy_x(w, b);
            p++;
            q = clamp_xy(v);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
        }
        i++;
        subp(&a, step);
        subp(&b, step);
        if (i >= count) {
            break;
        }
        v = vu0_copy_y(v, high);
        v = vu0_copy_x(v, b);
        q = clamp_xy(v);
        turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
        p++;
        for (j = 0; j < n; j++) {
            v = vu0_sub_xyz(v, cross);
            v = vu0_copy_x(v, a);
            w = v;
            v = clamp_xy(v);
            q = v;
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            v = vu0_copy_x(w, b);
            p++;
            q = clamp_xy(v);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
        }
        i++;
        subp(&a, step);
        subp(&b, step);
    }
    *out_count = p - points;
}
