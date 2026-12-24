/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "vu0.h"
typedef struct {
    vu0_q axis1, axis2, pos, interp, end;
    f32 angle1[3], speed1[3], scale1[3];
    f32 angle2[3], speed2[3], scale2[3];
    s32 release_timer;
    u8 *owner;
    s32 age, life, done, pad;
} Arc1;

s32 D_00221184 = 8;
extern Arc1 D_00396410[];
extern vu0_q func_00477B90(f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern s32 func_004534D0(s32 *);

/* Moves and animates each acid arc owned by the object, and frees it when its timers run out. */
void func_L01_004248A8(u8 *owner) {
    s32 i;
    for (i = 0; i < D_00221184; i++) {
        Arc1 *arc = &D_00396410[i];
        if (arc->owner == owner) {
            vu0_q span;
            f32 x, y, z;
            vu0_q r;
            r = func_00477B90(0.1f);
            arc->pos = vu0_add_xyz(arc->pos, r);
            span = vu0_sub_xyz(arc->end, arc->pos);
            arc->pos = *(vu0_q *)(owner + 0x10);
            arc->end = vu0_add_xyz(arc->pos, span);
            if (arc->age) {
                arc->angle1[0] = func_00453B10(arc->angle1[0], arc->speed1[0] * 100.0f);
                arc->angle1[1] = func_00453B10(arc->angle1[1], arc->speed1[1] * 100.0f);
                arc->angle1[2] = func_00453B10(arc->angle1[2], arc->speed1[2] * 100.0f);
                arc->angle2[0] = func_00453B10(arc->angle2[0], arc->speed2[0] * 100.0f);
                arc->angle2[1] = func_00453B10(arc->angle2[1], arc->speed2[1] * 100.0f);
                arc->angle2[2] = func_00453B10(arc->angle2[2], arc->speed2[2] * 100.0f);
            } else {
                arc->angle1[0] = func_00453B10(arc->angle1[0], arc->speed1[0] * 50.0f);
                arc->angle1[1] = func_00453B10(arc->angle1[1], arc->speed1[1] * 50.0f);
                arc->angle1[2] = func_00453B10(arc->angle1[2], arc->speed1[2] * 50.0f);
                arc->angle2[0] = func_00453B10(arc->angle2[0], arc->speed2[0] * 50.0f);
                arc->angle2[1] = func_00453B10(arc->angle2[1], arc->speed2[1] * 50.0f);
                arc->angle2[2] = func_00453B10(arc->angle2[2], arc->speed2[2] * 50.0f);
            }
            x = func_00453928(arc->angle1[0]) * arc->scale1[0];
            y = func_00453940(arc->angle1[1]) * arc->scale1[1];
            z = -func_00453940(arc->angle1[2]) * arc->scale1[2];
            arc->axis1 = vu0_set_xyz(arc->axis1, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            x = func_00453928(arc->angle2[0]) * arc->scale2[0];
            y = func_00453940(arc->angle2[1]) * arc->scale2[1];
            z = -func_00453940(arc->angle2[2]) * arc->scale2[2];
            arc->axis2 = vu0_set_xyz(arc->axis2, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            arc->interp = vu0_lerp_xyz(arc->pos, arc->end, vu0_float_x(1.0f - (f32)arc->age / (f32)arc->life));
            if (func_004534D0(&arc->age)) {
                if (!arc->done) {
                    arc->done = 1;
                }
                if (func_004534D0(&arc->release_timer)) {
                    arc->owner = 0;
                }
            }
        }
    }
}
