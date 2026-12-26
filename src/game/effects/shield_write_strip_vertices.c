/* cflags: -G16 -mno-split-addresses @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q a;
    vu0_q side;
    vu0_q step;
} Frame;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    Frame frame;
} Object;

f32 shield_row_width_scales[4] = { 1.4f, 1.35f, 1.23f, 0.9f };
extern vu0_q *D_00221270[];
extern f32 *ribbon_strip_uvs[];
extern u32 *ribbon_strip_colors[];

/* Writes the vertices, texture coordinates and colours of a seven row strip along the object. */
s32 shield_write_strip_vertices(Object *object, u32 color) {
    vu0_q *basis = &object->frame.a;
    vu0_q up, across;
    u32 clear;
    s32 row;
    s32 side;
    s32 rows = 7;
    s32 middle = rows / 2;

    up = vu0_scale_xyz(basis[2], vu0_const_x(0x3F800000));
    across = basis[1];
    up = vu0_scale_xyz(up, vu0_const_x(0x3EAAAAAB));
    clear = color & 0xFFFFFF;
    for (row = 0; row < rows; row++) {
        vu0_q base = vu0_add_xyz(object->pos, vu0_scale_xyz(up, vu0_float_x(middle - row)));
        f32 halfWidth = shield_row_width_scales[abs_asm(middle - row)] / shield_row_width_scales[0] * 0.5f;

        for (side = 0; side < 2; side++) {
            f32 sign = (side & 1) ? 1.0f : -1.0f;

            D_00221270[0][row * 2 + side] = vu0_add_xyz(base, vu0_scale_xyz(vu0_scale_xyz(across, vu0_load_x(shield_row_width_scales[abs_asm(middle - row)])), vu0_float_x(sign)));
            ribbon_strip_uvs[0][row * 4 + side * 2] = halfWidth * sign + 0.5f;
            ribbon_strip_uvs[0][row * 4 + side * 2 + 1] = row * (1.0f / (f32)(rows - 1));
            ribbon_strip_colors[0][row * 2 + side] = (row == 0 || row == rows - 1) ? clear : color;
        }
    }
    return rows * 2;
}
