/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    u8 *f10;
    u8 pad14[0x184 - 0x14];
    u8 *f184;
} Data;

extern Data D_00298A58;
extern f32 func_00472F10(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);
extern u8 *func_00495C00(u8 *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Puts thirty sparks around the moby in random directions when the mode is 1. Always returns 1. */
s32 func_L01_00493A58(u8 *moby, s32 mode) {
    vu0_q velocity;
    f32 x;
    f32 y;
    s32 i;
    s32 side;
    s32 color;
    u8 *particle;

    if (mode == 1) {
        velocity = vu0_join(vu0_pair_const(0, 0), vu0_pair_const(0, 0));
        for (i = 0; i < 30; i++) {
            x = func_00472F10(0.0f, 0.05f);
            y = func_00472F10(0.0f, 0.05f);
            velocity = vu0_set_xy(velocity, vu0_join(vu0_quad_floats(x, y), vu0_pair_const(0, 0)));
            side = func_00472E70(-1, 1);
            color = 0x133E49;
            if (func_00472E40(2)) {
                color = 0x302A5C68;
            }
            particle = func_00495C00(moby + 0x10, &velocity, 0x19, side, color, 0x133E49, 0,
                                     0.9f * 210000.0f, 0.315f * 210000.0f, func_00472EB8(0.6f, 1.0f));
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[3] = 0x44;
                particle[2] = func_00472E40(6) ? D_00298A58.f10[0] : D_00298A58.f184[3];
            }
        }
    }
    return 1;
}
