/* Not matching yet: BYTES 127/444 (tools/try_func.py func_00435558 --diff). Not part of the build. */
/* cflags: -G16 -mno-split-addresses @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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

f32 D_0021E9F0[4] = { 1.4f, 1.35f, 1.23f, 0.9f };
extern vu0_q *D_00221270[];
extern f32 *D_00221278[];
extern u32 *D_00221274[];

/* Writes the vertices, texture coordinates and colours of a seven row strip along the object. */
s32 func_00435558(Object *object, u32 color)
{
    s32 row, side;
    s32 rows = 7;
    s32 middle = rows / 2;
    vu0_q step;
    vu0_q axis;
    u32 clear = color & 0xFFFFFF;
    Frame *frame;

    frame = &object->frame;
    step = vu0_scale_xyz(frame->step, vu0_const_x(0x3F800000));
    step = vu0_scale_xyz(step, vu0_const_x(0x3EAAAAAB));
    axis = frame->side;
    for (row = 0; row < rows; row++) {
        f32 halfWidth = D_0021E9F0[abs_asm(middle - row)] / D_0021E9F0[0] * 0.5f;
        vu0_q base;
        vu0_q offset;
        offset = step;
        offset = vu0_scale_f(offset, (f32)(middle - row));
        base = object->pos;
        base = vu0_add_xyz(base, offset);
        for (side = 0; side < 2; side++) {
            f32 sign = (side & 1) ? 1.0f : -1.0f;
            vu0_q point = vu0_scale_xyz(axis, vu0_load_x(D_0021E9F0[abs_asm(middle - row)]));
            point = vu0_scale_f(point, sign);
            D_00221270[0][row * 2 + side] = vu0_add_xyz(base, point);
            D_00221278[0][row * 4 + side * 2] = halfWidth * sign + 0.5f;
            D_00221278[0][row * 4 + side * 2 + 1] = row * (1.0f / (f32)(rows - 1));
            D_00221274[0][row * 2 + side] = (row == 0 || row == rows - 1) ? clear : color;
        }
    }
    return rows * 2;
}
