/* Not matching yet: SIZE ours 1852 / disc 1860 (tools/try_func.py func_L01_00559E08 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    s8 f20;
    s8 f21;
    u8 pad22[2];
    u8 f24;
    u8 pad25[3];
    f32 f28;
    u8 pad2C[0x3C - 0x2C];
    s32 f3C;
    u8 pad40[4];
    f32 f44;
    f32 f48;
} Look;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    Look *look;
    Vec *points;
    u8 *f8;
    s32 capacity;
    s32 count;
    s32 head;
    f32 f18;
    u8 pad1C[4];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    vu0_q f30;
    vu0_q f40;
} Trail;

typedef struct {
    u64 pair;
} __attribute__((packed)) Pair;

typedef struct {
    vu0_q *points;
    u32 *colors;
    Pair *uvs;
    u8 padC[4];
} Strip;

extern f32 func_L01_005599A8(Trail *);
extern void func_L01_00559A58(Trail *, s32, f32, s32 *, f32 *);
extern vu0_q func_L01_00559CD8(Trail *, vu0_q, vu0_q, f32);
extern void func_L01_00559D58(Trail *, s32, vu0_q, vu0_q);
extern s32 func_L01_00559D98(Trail *, s32, s32, vu0_q *);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern Strip D_00222B10;

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;

    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    vu0_q r = *a;
    return vu0_sub_xyz(r, *b);
}
static __inline__ vu0_q same(const vu0_q *v) {
    return *v;
}
static __inline__ void copy_to(vu0_q *d, const vu0_q *s) {
    *d = *s;
}
static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b) {
    return dot(*a, *b);
}
static __inline__ void add_to(vu0_q *v, vu0_q d) {
    *v = vu0_add_xyz(*v, d);
}
static __inline__ void lerp_open(vu0_q a, vu0_q t) {
    vu0_q acc[1];

    __asm__("vaddax.xyz ACC, %1, $vf0x" : "=m"(acc[0]) : "j"(a));
    __asm__("vmsubax.xyz ACC, %1, %2x" : "=m"(acc[0]) : "j"(a), "j"(t), "m"(acc[0]));
}

static __inline__ vu0_q zero_apart(void) {
    vu0_q v;

    __asm__ __volatile__("qmtc2 $0, %0" : "=j"(v));
    return v;
}
static __inline__ vu0_q zero_v(void) {
    vu0_q v;

    __asm__ __volatile__("sq $0, %0" : "=m*r"(v));
    return v;
}
static __inline__ void clear(vu0_q *v) {
    *v = zero_v();
}

/* Draws the strip that has been collected. */
static __inline__ void draw(Look *look, s32 count) {
    if (count >= 3) {
        func_0044D2B8(&D_00222B10, look->f21, 1, 1);
        func_0044D538(&D_00222B10, look->f20);
        func_0044D938(&D_00222B10, count, 1, 1);
    }
}

/* Draws a trail as a strip of quads through its points. */
void func_L01_00559E08(void *unused, Trail *trail) {
    vu0_q uv[2];
    s32 color;
    f32 width;
    vu0_q direction, side, step;
    Look *look;
    Vec *point, *next;
    s32 count, i, index, n;
    f32 along, offset, far, total, rate;
    vu0_q to, move;

    for (n = 1; n != -1; n--) {
    }
    look = trail->look;
    count = 0;
    total = func_L01_005599A8(trail);
    along = 0.0f;
    trail->f20 = total;
    trail->f24 = 0.0f;
    if (look->f3C != 0) {
        trail->f24 = total * look->f48;
        trail->f24 = trail->f24 < look->f44 ? trail->f24 : look->f44;
    }
    if (trail->f24 > 0.0f) {
        trail->f28 = 1.0f / trail->f24;
        trail->f2C = 1.0f / (trail->f20 - trail->f24);
    } else {
        trail->f28 = 0.0f;
        trail->f2C = 1.0f / trail->f20;
    }
    rate = look->f28;
    offset = rate > 0.0f ? trail->f18 - 7.0f : trail->f18 + 7.0f;
    uv[0] = zero_apart();
    clear(&step);
    uv[1] = zero_apart();
    if (look->f24 != 0) {
        uv[1] = vu0_set_x(uv[1], vu0_float_x(offset));
        uv[0] = vu0_set_x(uv[0], vu0_float_x(offset));
        uv[1] = vu0_set_y(uv[1], vu0_const_x(0x3F800000));
        step = vu0_set_x(zero_apart(), vu0_float_x(rate));
    } else {
        uv[1] = vu0_set_y(uv[1], vu0_float_x(offset));
        uv[0] = vu0_set_y(uv[0], vu0_float_x(offset));
        uv[1] = vu0_set_x(uv[1], vu0_const_x(0x3F800000));
        step = vu0_set_y(step, vu0_float_x(rate));
    }
    point = &trail->points[trail->head];
    to = vu0_sub_xyz(trail->f30, *(vu0_q *)point);
    far = length(to);
    if (far > 0.01f) {
        direction = unit_of(to);
        func_L01_00559A58(trail, -1, 0.0f, &color, &width);
        along += far;
        side = func_L01_00559CD8(trail, direction, trail->f30, width);
        func_L01_00559D58(trail, 0, trail->f30, side);
        count = func_L01_00559D98(trail, 0, color, uv);
        move = vu0_scale_xyz(step, vu0_float_x(far));
        uv[0] = vu0_add_xyz(uv[0], move);
        uv[1] = vu0_add_xyz(uv[1], move);
    } else {
        direction = trail->f40;
        side = func_L01_00559CD8(trail, direction, trail->f30, width);
    }
    for (i = 1; i < trail->count; i++) {
        vu0_q before, now;

        index = (trail->head + trail->capacity - i) % trail->capacity;
        next = &trail->points[index];
        direction = *(vu0_q *)point;
        direction = vu0_sub_xyz(direction, *(vu0_q *)next);
        direction = vu0_scale_xyz(direction, vu0_float_x(1.0f / point->w));
        lerp_open(direction, vu0_const_x(0x3F000000));
        before = side;
        func_L01_00559A58(trail, index, along, &color, &width);
        now = func_L01_00559CD8(trail, direction, *(vu0_q *)point, width);
        copy_to(&side, &now);
        if (dot(now, before) < 0.0f) {
            draw(look, count);
            if (count != 0) {
                D_00222B10.colors[0] = D_00222B10.colors[count - 1];
                D_00222B10.uvs[0] = D_00222B10.uvs[count - 1];
                D_00222B10.points[0] = D_00222B10.points[count - 1];
                D_00222B10.colors[1] = D_00222B10.colors[count - 2];
                D_00222B10.uvs[1] = D_00222B10.uvs[count - 2];
                D_00222B10.points[1] = D_00222B10.points[count - 2];
                count = 2;
            }
            if (look->f24 != 0) {
                uv[0] = vu0_set_y(uv[0], vu0_float_x(1.0f - vec_y(uv[0])));
                uv[1] = vu0_set_y(uv[1], vu0_float_x(1.0f - vec_y(uv[1])));
            } else {
                uv[0] = vu0_set_x(uv[0], vu0_float_x(1.0f - vec_x(uv[0])));
                uv[1] = vu0_set_x(uv[1], vu0_float_x(1.0f - vec_x(uv[1])));
            }
        }
        func_L01_00559D58(trail, count, *(vu0_q *)point, now);
        count = func_L01_00559D98(trail, count, color, uv);
        move = vu0_scale_xyz(step, vu0_load_x(point->w));
        uv[0] = vu0_add_xyz(uv[0], move);
        uv[1] = vu0_add_xyz(uv[1], move);
        along += point->w;
        point = next;
    }
    if (trail->count >= 2) {
        func_L01_00559A58(trail, index, along, &color, &width);
        side = func_L01_00559CD8(trail, direction, *(vu0_q *)next, width);
        func_L01_00559D58(trail, count, *(vu0_q *)next, side);
        count = func_L01_00559D98(trail, count, color, uv);
    }
    draw(look, count);
}
