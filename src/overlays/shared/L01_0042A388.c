/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern s32 D_0021DE10[2];
extern u8 *D_00298958[];
extern void func_004726D8(vu0_q *, f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

s32 D_00221210 = 0x808080;
s32 D_00221214 = 0x404040;

/* Throws two bits of dirt up from a point, in a mix of two colours that depend on the level. */
void func_L01_0042A388(vu0_q *position)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        vu0_q velocity;
        f32 rise;
        f32 size;
        f32 mix;
        s32 color;
        u8 *particle;

        func_004726D8(&velocity, 0.06666667f, 0.09166667f);
        rise = fabs_asm(vu0_lane_z(velocity));
        rise += func_004725D8(2.0f, 3.5f) * 0.016666668f;
        velocity = vu0_set_zf(velocity, rise);
        size = func_004725D8(0.06f, 0.22f);
        mix = func_004725D8(0.0f, 1.5f);
        mix = mix > 1.0f ? 1.0f : mix;
        switch (D_0021DE10[0]) {
        case 0xD:
        case 0x21:
        case 0x35:
        case 0x49:
        case 0x770:
            color = func_00453C68(0x263438, 0x273538, mix);
            break;
        default:
            color = func_00453C68(D_00221214, D_00221210, mix);
            break;
        }
        particle = func_L00_00617B48(position, &velocity, func_00472590(45, 90), color, -2, 0xC8, 0x10,
                                     size * 210000.0f, size * 210000.0f, 0.0043333336f, 0);
        if (particle != 0) {
            particle[2] = D_00298958[0x61][func_00472560(3) + 10];
            particle[3] = 0x44;
        }
    }
}
