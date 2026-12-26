/* cflags: @divpad -ffast-math -fno-rerun-loop-opt -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

/* A square of the ground as it is handed on. */
typedef struct {
    f32 x;
    f32 y;
    f32 weight;
    f32 dist2;
    s32 key;
    u16 found;
    u16 bucket;
} TacticalHit;

/* What is kept for a square. */
typedef struct {
    u8 pad00[0x24];
    u16 frame_stamp;
    u8 pad26[0x30 - 0x26];
} TacticalCell;

typedef void (*Handler)(u8 *, TacticalHit *);

u16 D_0021E94C = 0;
extern f32 level_up_vector[2]; /* Its size keeps the address in one piece. */
extern TacticalCell tactical_cells[];

extern void vector_split_along_axis(const vu0_q *, const vu0_q *, vu0_q *, vu0_q *);
extern s32 tactical_bucket_add_cell(u16, u16);
extern s32 tactical_cell_find(u16, s32, u16 *);
extern s32 tactical_cell_alloc(u16 *, s32, f32);
extern int tactical_cell_clear(u16, long);
extern unsigned int tactical_brush_get_handler(unsigned char *);

/* The record of a square. */
static inline TacticalCell *entry_of(u16 index) {
    return &tactical_cells[index];
}

/* The smaller and the larger of two numbers; written as the compares that keep the running value first. */
static __inline__ f32 most(f32 a, f32 b) {
    return a > b ? a : b;
}
static __inline__ f32 least_of(f32 a, f32 b) {
    return a > b ? b : a;
}
static __inline__ f32 most_of(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Sets a point of the ground. */
static __inline__ void set_ground(vu0_q *v, f32 x, f32 y) {
    *v = vu0_set_xyz(*v, vu0_join(vu0_pair_floats(x, y), vu0_pair_const_q(0, 0)));
}

/* A point moved by an offset. */
static __inline__ vu0_q moved(const vu0_q *point, const vu0_q *offset) {
    return vu0_add_xyz(*point, *offset);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length_of(const vu0_q *p) {
    vu0_q saved[2];
    vu0_q v = *p;

    v = vu0_mul(v, v);
    v = vu0_sum_late_ones(v);
    return vu0_read_x(vu0_sqrt(v, saved));
}

/* The length of a vector on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_spent(vu0_sum_xy(vu0_square(v)), saved));
}

/* Like the circle painter, for a strip of the given width along the line from (x0, y0) to (x1,
   y1): finds or creates each cell inside it and runs the brush's handler. Returns 1. */
s32 tactical_map_paint_line(u8 *brush, s32 keep, f32 x0, f32 y0, f32 x1, f32 y1, f32 width, f32 height) {
    TacticalHit cell;
    vu0_q corner[4];
    s32 k;
    vu0_q offset;

    for (k = 3; k != -1; k--) {
    }
    set_ground(&corner[0], x0, y0);
    set_ground(&corner[3], x1, y1);
    {
        vu0_q side = vu0_sub_xyz(corner[3], corner[0]);
        vu0_q across, wide;
        f32 low_x, low_y, high_x, high_y;
        s32 left, right, top, bottom, row, column;

        wide = vu0_cross_xyz(side, *(vu0_q *)level_up_vector, side);
        offset = vu0_resize_copy(wide, width);
        across = offset;
        corner[1] = moved(&corner[0], &across);
        corner[2] = moved(&corner[3], &across);
        {
            f32 far, near = vec_x(corner[1]);

            far = most(vec_x(corner[3]), vec_x(corner[2]));
            high_x = vec_x(corner[0]);
            high_x = most_of(high_x, near);
            high_x = most_of(high_x, far);
            far = least_of(vec_x(corner[2]), vec_x(corner[3]));
            low_x = vec_x(corner[0]);
            low_x = least_of(low_x, vec_x(corner[1]));
            low_x = least_of(low_x, far);
        }
        {
            f32 far;

            far = most(vec_y(corner[3]), vec_y(corner[2]));
            high_y = vec_y(corner[0]);
            high_y = most_of(high_y, vec_y(corner[1]));
            high_y = most_of(high_y, far);
            far = least_of(vec_y(corner[2]), vec_y(corner[3]));
            low_y = vec_y(corner[0]);
            low_y = least_of(low_y, vec_y(corner[1]));
            low_y = least_of(low_y, far);
        }
        left = (s32)(low_x * 0.5f + 0.5f);
        if (left < 0) {
            left = 0;
        }
        if (left >= 512) {
            return 1;
        }
        right = (s32)(high_x * 0.5f + 0.5f);
        if (right > 512) {
            right = 512;
        }
        if (right < 0) {
            return 1;
        }
        top = (s32)(low_y * 0.5f + 0.5f);
        if (top < 0) {
            top = 0;
        }
        if (top >= 512) {
            return 1;
        }
        bottom = (s32)(high_y * 0.5f + 0.5f);
        if (bottom > 512) {
            bottom = 512;
        }
        if (bottom < 0) {
            return 1;
        }
        {
            Handler fn = (Handler)tactical_brush_get_handler(brush);

            if (fn == NULL) {
                return 1;
            }
            cell.weight = 1.0f;
            for (row = top; row <= bottom; row++) {
                for (column = left; column <= right; column++) {
                    vu0_q point, along, rest;
                    s32 outside;

                    offset = vu0_join(vu0_pair_floats((column - 0.5f) * 2.0f, (row - 0.5f) * 2.0f), vu0_pair_const_q(0, 0));
                    point = offset;
                    point = vu0_sub_xyz(point, corner[0]);
                    vector_split_along_axis(&point, &side, &along, &rest);
                    outside = 0;
                    if (dot(along, side) < 0.0f || dot(rest, across) < 0.0f || length_of(&side) < length_of(&along)
                        || length_of(&across) < length_of(&rest)) {
                        outside = 1;
                    }
                    if ((u8)outside) {
                        continue;
                    }
                    cell.key = column + (row << 9);
                    cell.bucket = (column & 0x3F) + ((row & 0x3F) << 6);
                    if (tactical_cell_find(cell.bucket, cell.key, &cell.found) == 0) {
                        if (tactical_cell_alloc(&cell.found, cell.key, height) == 0) {
                            continue;
                        }
                        if (tactical_bucket_add_cell(cell.bucket, cell.found) == 0) {
                            continue;
                        }
                        if (tactical_cell_find(cell.bucket, cell.key, &cell.found) == 0) {
                            continue;
                        }
                    }
                    if (brush[0x11] == 1 || brush[0x11] == 2) {
                        cell.x = -vec_x(rest);
                        cell.y = -vec_y(rest);
                        cell.dist2 = cell.x * cell.x + cell.y * cell.y;
                    }
                    if (keep == 0 && D_0021E94C != entry_of(cell.found)->frame_stamp) {
                        if (tactical_cell_clear(cell.found, 1) == 0) {
                            return 1;
                        }
                        entry_of(cell.found)->frame_stamp = D_0021E94C;
                    }
                    if (brush[0x10] != 0) {
                        cell.weight = 1.0f - flat_length(rest) / flat_length(across);
                    }
                    fn(brush, &cell);
                }
            }
        }
    }
    return 1;
}
