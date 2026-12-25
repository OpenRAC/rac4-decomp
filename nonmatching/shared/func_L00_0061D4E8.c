/* Not matching yet: SIZE ours 1156 / disc 1160 (tools/try_func.py func_L00_0061D4E8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x270];
    vu0_q up;
} Body;

typedef union {
    vu0_q q;
    f32 f[4];
} Point;

typedef union {
    s32 count;
    Point points[1];
} Path;

extern Path *D_00275440[];

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void unit(vu0_q *v) {
    vu0_normalize(v);
}

/* Whether a segment of the path is switched off: both of its ends are marked 0. */
static __inline__ s32 is_gap(const Point *at) {
    s32 gap = 0;

    if (at[1].f[3] == 0.0f && at[2].f[3] == 0.0f) {
        gap = 1;
    }
    return gap;
}

/* Whether a vector is shorter than a limit. */
static __inline__ s32 is_within(vu0_q v, f32 limit) {
    s32 within = 1;

    if (!(length(v) < limit)) {
        within = 0;
    }
    return within;
}

/*
 * Pushes a point out of the walls of a path: a point closer than radius to a segment is moved to that
 * distance, and at the end back to its old height above the body's own floor. Gives 1 when it was moved.
 */
s32 func_L00_0061D4E8(Body *body, s32 index, const vu0_q *from, vu0_q *to, f32 radius) {
    vu0_q point = *from;
    f32 height = dot(point, body->up);
    Path *path = D_00275440[index];
    s32 hit = 0;
    s32 i;

    for (i = 0; i < path->count - 1; i++) {
        const Point *at = &path->points[i];

        if (!(u8)is_gap(at)) {
            vu0_q v, near, start, offset, side, line, edge;
            vu0_q along;
            f32 far, place;

            start = vu0_sub_xyz(point, at[1].q);
            line = vu0_sub_xyz(at[2].q, at[1].q);
            start = vu0_sub_xyz(start, vu0_resize_at(&body->up, dot(start, body->up)));
            offset = start;
            v = vu0_sub_xyz(line, vu0_resize_at(&body->up, dot(line, body->up)));
            along = v;
            vu0_normalize(&along);
            side = vu0_cross_xyz(offset, along, offset);
            if (!(radius < fabs_asm(dot(side, body->up)))) {
                far = length(v);
                place = dot(offset, along);
                if (far < place || place < 0.0f) {
                    if ((u8)is_within(offset, radius)) {
                        point = vu0_add_xyz(vu0_resize_at(&offset, radius), at[1].q);
                        hit = 1;
                    }
                } else {
                    v = vu0_resize_at(&along, place);
                    start = v;
                    v = vu0_sub_xyz(offset, start);
                    v = vu0_resize_at(&v, radius);
                    point = vu0_add_xyz(vu0_add_xyz(v, start), at[1].q);
                    hit = 1;
                }
            }
        }
    }
    if (hit) {
        *to = vu0_add_xyz(point, vu0_resize_own_ones(&body->up, height - dot(point, body->up)));
    }
    return hit;
}
