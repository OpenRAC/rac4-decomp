/* Not matching yet: BYTES 71/724 (23 words differ) (tools/try_func.py func_L01_00482370 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x60];
    vu0_q centre;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern s32 func_00472560(s32);
extern void func_00493040(vu0_q *, s32, s32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern u8 *func_00492B90(vu0_q *, vu0_q *, f32, f32, s32);

/* Throws up one glowing piece from a random point of a circle of radius up to 3.5 round the moby's centre. position and
 * velocity are read before they are set, as on the disc: all four lanes are set in turn. */
void func_L01_00482370(Moby *moby) {
    Vars *vars = moby->vars;
    f32 angle;
    f32 radius;
    f32 size;
    f32 height;
    f32 value;
    f32 scale;
    u8 *particle;
    vu0_q position;
    vu0_q velocity;
    vu0_q zero;
    vu0_q z;

    angle = func_00472690();
    radius = func_004725D8(0.0f, 3.5f);
    value = func_00453928(angle) * radius;
    position = vu0_set_x(position, vu0_float_x(value));
    value = func_00453940(angle) * radius;
    z = vu0_const_x(0);
    position = vu0_set_y(position, vu0_float_x(value));
    zero = vu0_w_bits(0);
    position = vu0_set_z(position, z);
    position = vu0_set_w(position, zero);
    position = vu0_add_xyz(position, vars->centre);
    value = func_004725D8(-0.3f, 0.3f);
    velocity = vu0_set_x(velocity, vu0_float_x(value));
    value = func_004725D8(-0.3f, 0.3f);
    velocity = vu0_set_y(velocity, vu0_float_x(value));
    value = func_004725D8(0.6f, 1.2f);
    velocity = vu0_set_z(velocity, vu0_float_x(value));
    velocity = vu0_set_w(velocity, zero);
    height = *(f32 *)((u8 *)vars + 0x68) + 1.2f;
    velocity = vu0_resize_at(&velocity, func_004725D8(0.0033333336f, 0.010000001f));
    size = func_004725D8(0.1f, 0.15f);
    if (func_00472560(20) == 0) {
        func_00493040(&position, 0, 0x88206880, size * 0.01f, 210.00002f);
    }
    scale = size * 210000.0f;
    particle = func_00492B90(&position, &velocity, scale, height,
                             func_00453C68(0x88203050, 0x882098A0, func_004725D8(0.0f, 1.0f)));
    if (particle) {
        particle[3] = 0x44;
    }
}
