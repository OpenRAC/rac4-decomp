/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern s32 D_0021DE10[2];
extern u8 *D_00298958[];
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws four to seven bits of dirt up from a point, roughly in a direction, in a colour that depends on the level. */
void func_L01_0047B450(vu0_q position, vu0_q direction)
{
    s32 count = func_00472590(4, 7);
    s32 i;

    for (i = 0; i < count; i++) {
        vu0_q velocity;
        f32 fall;
        f32 rise;
        f32 size;
        s32 life;
        s32 spin;
        s32 color;
        u8 *particle;

        func_00472798(&velocity, 0.0f, 0.25f);
        velocity = vu0_add_xyz(velocity, direction);
        velocity = vu0_resize_at(&velocity, func_004725D8(2.0f, 12.0f) * 0.016666668f);
        fall = 15.6f;
        rise = func_004725D8(5.0f, 11.0f) * 0.016666668f;
        velocity = vu0_set_zf(velocity, rise);
        size = func_004725D8(0.08f, 0.25f);
        life = func_00472590(70, 120);
        spin = func_00472590(-2, 2);
        switch (D_0021DE10[0]) {
        case 6:
        case 0x1A:
        case 0x2E:
            color = func_00472560(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        default:
            color = func_00472560(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        particle = func_L00_00617B48(&position, &velocity, life, color, spin, 0x7F, 0x7F, size * 210000.0f,
                                     size * 210000.0f, fall * 0.00027777778f, 0);
        if (particle != 0) {
            particle[2] = D_00298958[0x61][func_00472560(3) + 10];
            particle[3] = 0x44;
        }
    }
}
