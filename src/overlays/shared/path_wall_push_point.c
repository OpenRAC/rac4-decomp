/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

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

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A vector scaled to the length 1. */
static __inline__ vu0_q direction(vu0_q v) {
    vu0_q unit = v;

    vu0_normalize_by(&unit, vu0_ones());
    return unit;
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
    return length(v) < limit;
}

/*
 * Pushes a point out of the walls of a path: a point closer than radius to a segment is moved to that
 * distance, and at the end back to its old height above the body's own floor. Gives 1 when it was moved.
 */
s32 path_wall_push_point(Body *body, s32 index, const vu0_q *from, vu0_q *to, f32 radius) {
    vu0_q point = *from;
    f32 height = dot(point, body->up);
    Path *path = D_00275440[index];
    s32 hit = 0;
    s32 whole;
    s32 i;

    for (i = 0; i < path->count - 1; i++) {
        const Point *at = &path->points[i];
        /*
         * FAKEMATCH: the flag is in $a2 on the disc and still in use behind its test (andi $v0, $a2, 0xFF). As a plain variable it
         * dies there, and global-alloc gives it $v0, the register of the andi; the empty asm keeps it alive.
         */
        register s32 gap __asm__("$6") = is_gap(at);

        if (!(u8)gap) {
            vu0_q v, start, near, offset, side, line, edge;
            vu0_q along;
            f32 far, place;

            /* FAKEMATCH: the use of the flag that keeps it alive, see above. */
            __asm__("" : : "r"(gap));
            whole = 1;
            start = vu0_sub_xyz(point, at[1].q);
            line = vu0_sub_xyz(at[2].q, at[1].q);
            offset = vu0_sub_xyz(start, vu0_resize_if(&body->up, dot(start, body->up), whole));
            whole = 1;
            edge = vu0_sub_xyz(line, vu0_resize_if(&body->up, dot(line, body->up), whole));
            along = direction(edge);
            side = vu0_cross_xyz(offset, along, offset);
            if (!(radius < fabs_asm(dot(side, body->up)))) {
                far = length(edge);
                place = dot(offset, along);
                if (far < place || place < 0.0f) {
                    if ((u8)is_within(offset, radius)) {
                        point = vu0_add_xyz(vu0_resize_at(&offset, radius), at[1].q);
                        hit = 1;
                    }
                } else {
                    v = vu0_resize_if(&along, place, whole);
                    near = v;
                    v = vu0_sub_xyz(offset, near);
                    v = vu0_resize_at(&v, radius);
                    point = vu0_add_xyz(vu0_add_xyz(v, near), at[1].q);
                    hit = 1;
                }
            }
        }
    }
    if (hit) {
        whole = 1;
        *to = vu0_add_xyz(point, vu0_resize_if(&body->up, height - dot(point, body->up), whole));
    }
    return hit;
}
