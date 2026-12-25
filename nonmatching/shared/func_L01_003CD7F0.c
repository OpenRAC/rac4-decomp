/* Not matching yet: SIZE ours 1984 / disc 1972 (tools/try_func.py func_L01_003CD7F0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"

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

typedef struct {
    u8 pad00[0x30];
} Row;

Moby *D_00220B70 = 0;
extern s32 D_00390250[];
extern u8 *D_00222C18;
extern Cuboid *D_00222DA0;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A point from the rim of a cylinder: the z and y of a vector as x and y. */
static __inline__ vu0_q side_of(vu0_q v, vu0_q none) {
    return join(vu0_quad_floats(vec_z(v), vec_y(v)), none);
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
    s32 bits, q;

    sum = vu0_sum_xy(vu0_mul(*v, *v));
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *v;
        __asm__("vmulq.xy %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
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

static __inline__ void addp(vu0_q *v, vu0_q b) {
    *v = vu0_add_xyz(*v, b);
}

static __inline__ void subp(vu0_q *v, vu0_q b) {
    *v = vu0_sub_xyz(*v, b);
}

static __inline__ void set_x(vu0_q *v, vu0_q x) {
    *v = vu0_set_x(*v, x);
}

static __inline__ void put_x(vu0_q *v, vu0_q x) {
    *v = vu0_copy_x(*v, x);
}

static __inline__ void put_y(vu0_q *v, vu0_q y) {
    *v = vu0_copy_y(*v, y);
}

static __inline__ void put(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Writes the point pairs of a ribbon strip along the inside of a cylinder, alternating the sweep direction per row. */
void func_L01_003CD7F0(s32 index, vu0_q pos, vu0_q side, vu0_q along, s32 n, s32 total, s32 start, s32 max, s32 *outCount, vu0_q *buf) {
    vu0_q m[3];
    Cuboid *cuboid;
    vu0_q corner, from, to, v, a, b, step, cross, low, high, d, q, w;
    vu0_q *p;
    vu0_q none = vu0_pair_const_q(0, 0);
    f32 dx, dy;
    s32 count, i, j, acc;

    cuboid = &D_00222DA0[*(s32 *)((D_00390250[index] << 2) + *(s32 *)(D_00222C18 + D_00220B70->vars->arena * 0x30 + 0x40))];
    a = join(none, none);
    step = a;
    low = join(vu0_pair_const_q(0, 0xBF800000), none);
    high = join(vu0_pair_const_q(0, 0x3F800000), none);
    dx = 2.0f / total;
    dy = 2.0f / n;
    corner = vu0_add_xyz(cuboid->center, vu0_scale_xyz(cuboid->axes[0], vu0_const_x(0x3F800000)));
    from = vu0_sub_xyz(pos, corner);
    to = vu0_add_xyz(vu0_add_xyz(from, side), along);
    from = side_of(vu0_turn_acc(from, cuboid->inverse, acc), none);
    to = side_of(vu0_turn_acc(to, cuboid->inverse, acc), none);
    d = vu0_scale_xyz(vu0_sub_xyz(from, to), vu0_const_x(0x3F000000));
    m[0] = cuboid->axes[2];
    m[1] = cuboid->axes[1];
    m[2] = cuboid->axes[0];
    dx *= vec_x(d);
    put_y(&low, to);
    v = vu0_copy_y(vu0_set_zw(none, join(none, vu0_pair_const_q(0x3F800000, 0x3F800000))), low);
    set_x(&step, vu0_float_x(dx));
    dy *= vec_y(d);
    set_x(&a, vu0_float_x(vec_x(from) - vec_x(step) * start));
    put(&cross, join(vu0_zero_and_y(dy), none));
    put_y(&high, from);
    count = total - start;
    if (count >= max) {
        count = max;
    }
    b = a;
    subp(&b, step);
    v = vu0_copy_x(v, a);
    p = buf;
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
            w = vu0_copy_x(v, a);
            q = clamp_xy(w);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
            v = vu0_copy_x(w, b);
            q = clamp_xy(v);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
        }
        i++;
        subp(&b, step);
        subp(&a, step);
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
            w = vu0_copy_x(v, a);
            q = clamp_xy(w);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
            v = vu0_copy_x(w, b);
            q = clamp_xy(v);
            turn_to(p, &q, m[0], m[1], m[2], cuboid->center);
            p++;
        }
        i++;
        subp(&a, step);
        subp(&b, step);
    }
    *outCount = p - buf;
}
