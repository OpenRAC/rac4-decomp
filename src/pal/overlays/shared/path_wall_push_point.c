/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x270];
    vu0_q up;
} Mover;

extern vu0_q *D_0026F740[];

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/*
 * vu0_resize_by with a caller's state for the root: the two resizes in the
 * loop share it, and the ones come in as a copy.
 */
#define RESIZE(v, length, ones, state) __extension__({ \
    vu0_q ones_ = (ones); \
    const vu0_q *weight_ = &ones_; \
    f32 length_ = (length); \
    vu0_q out_, r_, sum_; \
    vu0_q saved_[2]; \
    s32 bits_; \
    vu0_resize_begin(v, length_, vu0_sum_lo_xyz(vu0_mul(out_, out_), *weight_), r_, out_, sum_, state); \
    saved_[0] = sum_; \
    __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_)); \
    if (bits_) { \
        __asm__("vwaitq" : : "h"(state)); \
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out_) : "0"(r_) : "hi"); \
    } else { \
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out_)); \
    } \
    out_; \
})

/* vu0_normalize_xyz on a copy, with the two stores of the zero case in the order of vu0_normalize. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q *unit = &v;
    vu0_q saved[2], sum, r;

    sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    if (vu0_begin_normalize(sum, saved)) {
        r = vu0_apply_unit_xyz(unit);
        *unit = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(sum));
        v = saved[1] = r;
    }
    return v;
}

/* No way between two points of a path. */
static __inline__ s32 is_gap(const vu0_q *point) {
    return vu0_lane_w(point[0]) == 0.0f && vu0_lane_w(point[1]) == 0.0f;
}

static __inline__ s32 is_near(vu0_q v, f32 radius) {
    return length_of(v) < radius;
}

/*
 * Keeps a position within a radius of a path, measured across the mover's up
 * axis. A point list starts with its count; two points in a row with w 0 have
 * no way between them. Gives 1 and the position if a piece is near enough.
 */
s32 path_wall_push_point(Mover *mover, s32 index, const vu0_q *position, vu0_q *out, f32 radius) {
    vu0_q at = *position;
    f32 height = dot(at, mover->up);
    vu0_q *path = D_0026F740[index];
    s32 found = 0;
    s32 i, state;
    vu0_q ones = vu0_ones();

    for (i = 0; i < *(s32 *)path - 1; i++) {
        vu0_q offset, segment, across, along, dir;
        f32 length, way;
        u8 gap = is_gap(&path[i + 1]);

        if (gap) {
            continue;
        }
        offset = vu0_sub_xyz(at, path[i + 1]);
        segment = vu0_sub_xyz(path[i + 2], path[i + 1]);
        way = dot(offset, mover->up);
        across = vu0_sub_xyz(offset, RESIZE(&mover->up, way, ones, state));
        way = dot(segment, mover->up);
        along = vu0_sub_xyz(segment, RESIZE(&mover->up, way, ones, state));
        dir = unit_of(along);
        if (radius < fabs_asm(dot(vu0_cross_xyz(across, dir, across), mover->up))) {
            continue;
        }
        length = length_of(along);
        way = dot(across, dir);
        if (length < way || way < 0.0f) {
            u8 near = is_near(across, radius);

            if (!near) {
                continue;
            }
            at = vu0_add_xyz(RESIZE(&across, radius, vu0_ones(), state), path[i + 1]);
            found = 1;
        } else {
            vu0_q side;

            side = RESIZE(&dir, way, vu0_ones(), state);
            offset = side;
            side = vu0_sub_xyz(across, offset);
            side = RESIZE(&side, radius, vu0_ones(), state);
            at = vu0_add_xyz(vu0_add_xyz(side, offset), path[i + 1]);
            found = 1;
        }
    }
    if (found) {
        vu0_q up = mover->up;

        *out = vu0_add_xyz(at, vu0_resize_own_ones(&up, height - dot(at, up)));
    }
    return found;
}
