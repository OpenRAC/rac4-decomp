/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

extern s32 current_level[2];
extern u8 *D_00298A58[];
extern void func_00472FB8(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

s32 D_L01_002212C0 = 0x808080;
s32 D_L01_002212C4 = 0x404040;

/* Throws two bits of dirt up from a point, in a mix of two colours that depend on the level. */
void func_L01_0042B008(vu0_q *position)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        vu0_q velocity;
        f32 rise;
        f32 size;
        f32 mix;
        s32 color;
        u8 *particle;

        func_00472FB8(&velocity, 0.080000006f, 0.11000001f);
        rise = fabs_asm(vu0_lane_z(velocity));
        rise += func_00472EB8(2.0f, 3.5f) * 0.020000001f;
        velocity = vu0_set_zf(velocity, rise);
        size = func_00472EB8(0.06f, 0.22f);
        mix = func_00472EB8(0.0f, 1.5f);
        mix = mix > 1.0f ? 1.0f : mix;
        switch (current_level[0]) {
        case 0xD:
        case 0x21:
        case 0x35:
        case 0x49:
        case 0x770:
            color = func_00454480(0x263438, 0x273538, mix);
            break;
        default:
            color = func_00454480(D_L01_002212C4, D_L01_002212C0, mix);
            break;
        }
        particle = func_L00_0061AB40(position, &velocity, func_00472E70(37, 75), color, -2, 0xC8, 0x10,
                                     size * 210000.0f, size * 210000.0f, 0.0062400005f, 0);
        if (particle != 0) {
            particle[2] = D_00298A58[0x61][func_00472E40(3) + 10];
            particle[3] = 0x44;
        }
    }
}
