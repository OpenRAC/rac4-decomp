/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    struct {
        u8 x;
        u8 pad1[3];
        u8 y;
        u8 pad5[3];
        u8 z;
        u8 pad9[3];
        f32 radius;
        u8 pad10[0xD];
        u8 class_index;
        u8 flags;
        u8 pad1F;
    } b;
} Bounds;

typedef struct {
    vu0_q r[4];
} Matrix;

typedef struct {
    u8 pad0[0x50];
    union { vu0_q center; struct { f32 c[3]; f32 radius; } f; } u;
} Class;

extern Bounds *level_tie_bounds;
extern Matrix *level_tie_matrices;
extern Class *level_tie_classes[];
extern s32 *hero_count_ptr;
extern Bounds *split_screen_tie_bounds[];

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The same length with the root kept in its slot. */
static __inline__ f32 row_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Recomputes the bounding sphere of an instance from its class sphere and matrix, caches the
   inverse row lengths in the matrix and copies the sphere to the other views. */
void tie_bounds_update(s32 index, s32 mark) {
    Bounds *bounds = &level_tie_bounds[index];
    Matrix *matrix = &level_tie_matrices[index];
    s32 low_x = 0;
    s32 low_y = 0;
    s32 low_z = 0;
    f32 scale;
    s32 view;

    if (bounds->b.flags & 2) {
        low_x = bounds->b.x & 0x3F;
        low_y = bounds->b.y & 0x3F;
        low_z = bounds->b.z & 0x3F;
    }
    bounds->q = vu0_turn(level_tie_classes[bounds->b.class_index]->u.center, matrix->r);
    scale = length_of(matrix->r[0]);
    scale = fmax_asm(scale, length_of(matrix->r[1]));
    scale = fmax_asm(scale, length_of(matrix->r[2]));
    bounds->b.radius = level_tie_classes[bounds->b.class_index]->u.f.radius * scale;
    bounds->q = vu0_scale(bounds->q, vu0_float_x(vu0_load_f(&((f32 *)&matrix->r[3])[3])));
    bounds->q = vu0_add_xyz(bounds->q, matrix->r[3]);
    scale = 1.0f / row_length(matrix->r[0]);
    ((f32 *)&matrix->r[0])[3] = scale;
    scale = 1.0f / row_length(matrix->r[1]);
    ((f32 *)&matrix->r[1])[3] = scale;
    ((f32 *)&matrix->r[2])[3] = 1.0f / row_length(matrix->r[2]);
    if (mark) {
        bounds->b.flags |= 1;
    }
    if (*hero_count_ptr >= 2) {
        for (view = 1; view < *hero_count_ptr; view++) {
            split_screen_tie_bounds[view][index].q = bounds->q;
            split_screen_tie_bounds[view][index].b.flags = bounds->b.flags;
        }
    }
    if (bounds->b.flags & 2) {
        bounds->b.x = low_x | (bounds->b.x & 0xC0);
        bounds->b.y = low_y | (bounds->b.y & 0xC0);
        bounds->b.z = low_z | (bounds->b.z & 0xC0);
    }
}
