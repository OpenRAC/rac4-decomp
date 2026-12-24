/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef union {
    s32 count;
    vu0_q point;
} Path;

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The point a distance further along a path than a moby is; returns the path point before it. */
s32 func_L08_00587EF8(u8 *moby, Path *path, vu0_q *out, s32 i, s32 dir, f32 ahead) {
    s32 next;
    s32 last;
    vu0_q from, step;
    f32 size;
    f32 along;

    last = path->count - 1;
    if (i == last) {
        next = 0;
        if (dir <= 0) {
            next = path->count - 2;
        }
    } else {
        if (i == 0) {
            next = 1;
            if (dir < next) {
                next = last;
            }
        } else {
            next = i + dir;
        }
    }
    from = path[i + 1].point;
    step = vu0_sub_xyz(path[next + 1].point, from);
    size = length(step);

    step = unit_of(step);
    along = dot(vu0_sub_xyz(*(vu0_q *)(moby + 0x10), path[i + 1].point), step) + ahead;
    if (size < along) {
        vu0_q here;
        s32 last;

        i = next;
        last = path->count - 1;
        if (i == last) {
            next = 0;
            if (dir <= 0) {
                next = path->count - 2;
            }
        } else {
            if (i == 0) {
                next = 1;
                if (dir < next) {
                    next = last;
                }
            } else {
                next = i + dir;
            }
        }
        along -= size;
        here = path[i + 1].point;
        step = vu0_sub_xyz(path[next + 1].point, here);
        step = unit_of(step);
    }
    step = vu0_resize_at(&step, along);
    *out = vu0_add_xyz(step, path[i + 1].point);
    return i;
}
