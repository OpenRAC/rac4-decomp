/* cflags: -G16 -mno-split-addresses @divpad -mvu0-use-vf0-vf5 */



#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xB0];
    vu0_q up;
    vu0_q axis;
} Obj;

extern vu0_q *D_00221270[];
extern u32 *ribbon_strip_colors[];
extern f32 *ribbon_strip_uvs[];

/* A vector with length one. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Builds the two vertices of each row of a strip around the object, with their colours and texture coordinates. The loop over the rows is a
   goto inside do { } while (0): as a plain for loop the compiler moves its constants out of it, which the disc does not. */
s32 shield_write_band_vertices(Obj *object, f32 *radii, s32 color, f32 u_offset, f32 spacing, f32 width, f32 u_scale) {
    vu0_q up, across, step;
    s32 row;
    s32 side;
    s32 rows;
    f32 half;

    across = unit(object->axis);
    step = vu0_scale_xyz(across, vu0_float_x(width));
    up = object->up;
    rows = 2;
    half = 0.5f;
    row = 0;
next:
    do {
        vu0_q base = vu0_add_xyz(vu0_add_xyz(object->position, step), vu0_scale_xyz(across, vu0_float_x(row * spacing * half)));
        f32 halfWidth = radii[row] / radii[0] * half;

        for (side = 0; side < 2; side++) {
            f32 sign = (side & 1) ? 1.0f : -1.0f;

            D_00221270[0][row * 2 + side] = vu0_add_xyz(base, vu0_scale_xyz(vu0_scale_xyz(up, vu0_load_x(radii[row])), vu0_float_x(sign)));
            ribbon_strip_uvs[0][row * 4 + side * 2] = (halfWidth * sign + 0.5f + u_offset) * u_scale;
            ribbon_strip_uvs[0][row * 4 + side * 2 + 1] = row;
            ribbon_strip_colors[0][row * 2 + side] = color;
        }
        row++;
        if (row < rows) goto next;
    } while (0);
    return rows * 2;
}
