#include "common.h"

/* Move one 52-byte record of the table towards a new point, or reset it when its timer is not positive. */
extern void func_00497880(s32, void *, void *);
extern u8 D_306F28[];
extern u8 D_306F2C[];
extern u8 D_3070D8[];

/* Gives a box a new rectangle, converting between player and full-screen coordinates, and starts
   an animation from the current one when it is visible; otherwise sets it at once. */
void func_0049BFC0(s32 context, s32 box_index, s32 full_screen_coords, f32 x, f32 y, f32 width, f32 height)
{
    f32 tmp[2];
    f32 *box;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;

    if (context == 4) {
        box = (f32 *)((box_index * 0x34) + D_306F2C);
    } else {
        box = (f32 *)((D_3070D8 + (context << 9)) + box_index * 0x34);
    }
    if (full_screen_coords != D_306F28[0]) {
        func_00497880(context, tmp, &tmp[1]);
        if (full_screen_coords != 0) {
            x -= tmp[0];
            y -= tmp[1];
        } else if (D_306F28[0] != 0) {
            x += tmp[0];
            y += tmp[1];
        }
    }
    if (box[10] > 0.0f) {
        t1 = box[5] + box[1];
        t3 = box[6] + box[2];
        t2 = box[7] + box[3];
        t0 = box[8] + box[4];
        box[5] = t1;
        box[0] = 0.0f;
        box[6] = t3;
        box[1] = x - t1;
        box[7] = t2;
        box[2] = y - t3;
        box[3] = width - t2;
        box[8] = t0;
        box[4] = height - t0;
    } else {
        box[0] = 1.0f;
        box[6] = y;
        box[7] = width;
        box[8] = height;
        box[1] = 0.0f;
        box[2] = 0.0f;
        box[3] = 0.0f;
        box[4] = 0.0f;
        box[5] = x;
    }
}
