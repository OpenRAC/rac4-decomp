/* Not matching yet: BYTES 2/580 (2 words differ) (tools/try_func.py func_L01_0041C868 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern vu0_q D_002301C0[];
extern s32 D_002239D0;
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void *func_00492EC8(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);

/* Two floats as the low and high words of a doubleword. */
static __inline__ u64 vu0_pair_f(f32 lo, f32 hi) {
    u64 pair;
    __asm__("pextlw %0, %2, %1" : "=r"(pair) : "r"(lo), "r"(hi));
    return pair;
}

/* A float as the low word of a doubleword, zero above it. */
static __inline__ u64 vu0_low_f(f32 lo) {
    u64 pair;
    __asm__("pextlw %0, $0, %1" : "=r"(pair) : "r"(lo));
    return pair;
}

/* Throws 15 grey sparks from origin, spread about the direction to a fixed point. */
void func_L01_0041C868(vu0_q *origin) {
    vu0_q position, velocity;
    vu0_q delta, offset;
    u64 xy, zw;
    f32 angle, speed, tilt, yaw;
    f32 x, y, z;
    f32 scale;
    s32 spin, i;

    delta = vu0_sub_xyz(D_002301C0[0], *origin);
    angle = func_004539F0(vec_x(delta), vec_y(delta));
    for (i = 14; i >= 0; i--) {
        speed = func_004725D8(0.5f, 1.0f);
        spin = func_00472630(1.0f, 2.0f);
        func_004725D8(0.05f, 0.2f);
        scale = 210000.0f;
        tilt = func_004725D8(0.0f, 1.3962634f);
        yaw = func_00453B10(angle, func_00472630(0.0f, 1.3962634f));
        velocity = func_004FE850(&D_002239D0, speed * 0.016666668f, yaw, tilt);
        x = func_00472630(0.0f, 0.1f);
        y = func_00472630(0.0f, 0.1f);
        z = func_00472630(0.0f, 0.1f);
        position = vu0_add_xyz(*origin, vu0_pack(vu0_pair_f(x, y), vu0_low_f(z)));
        func_00492EC8(&position, &velocity, 30, 0x7F, 0x7F7F7F, spin, func_004725D8(0.05f, 0.2f) * scale, 500.0f, 1.0f,
                      0.0f, 2.0f);
    }
}
