/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xAC];
    u8 *vars; /* the centre is at 0x60 */
} Moby;

extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern s32 func_00472560(s32);
extern void func_00493040(vu0_q *, s32, s32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern u8 *func_00492B90(vu0_q *, vu0_q *, f32, f32, s32);

/* A vector with its w lane cleared. */
static __inline__ vu0_q clear_w(vu0_q v) {
    return vu0_set_w(v, vu0_w_bits_q(0));
}

/* Throws up one glowing piece from a random point of a circle of radius up to 3.5 round the moby's centre. position and
 * velocity are read before they are set, as on the disc: all four lanes are set in turn. */
void func_L01_00482370(Moby *moby) {
    u8 *vars = moby->vars;
    f32 angle;
    f32 radius;
    f32 size;
    f32 height;
    f32 value;
    f32 scale;
    u8 *particle;
    vu0_q position;
    vu0_q velocity;

    angle = func_00472690();
    radius = func_004725D8(0.0f, 3.5f);
    value = func_00453928(angle) * radius;
    position = vu0_set_x(position, vu0_float_x(value));
    value = func_00453940(angle) * radius;
    position = vu0_set_y(position, vu0_float_x(value));
    position = vu0_set_z(position, vu0_const_x(0));
    position = clear_w(position);
    position = vu0_add_xyz(*(vu0_q *)(vars + 0x60), position);
    value = func_004725D8(-0.3f, 0.3f);
    velocity = vu0_set_x(velocity, vu0_float_x(value));
    value = func_004725D8(-0.3f, 0.3f);
    velocity = vu0_set_y(velocity, vu0_float_x(value));
    value = func_004725D8(0.6f, 1.2f);
    velocity = vu0_set_z(velocity, vu0_float_x(value));
    velocity = clear_w(velocity);
    height = *(f32 *)(vars + 0x68) + 1.2f;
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
