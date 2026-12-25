/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

extern s32 current_level[2];
extern u8 *D_00298A58[];
extern void func_00472FB8(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws 20 to 30 small bits of dirt up from a point, in a colour that depends on the level. */
void func_L01_004735A0(vu0_q position)
{
    s32 count = func_00472E70(20, 30);
    s32 i;

    for (i = 0; i < count; i++) {
        vu0_q velocity;
        f32 fall = 15.6f;
        f32 rise;
        f32 size;
        s32 color;
        u8 *particle;

        func_00472FB8(&velocity, 0.040000003f, 0.24000001f);
        rise = func_00472EB8(5.0f, 11.0f) * 0.020000001f;
        velocity = vu0_set_zf(velocity, rise);
        size = func_00472EB8(0.08f, 0.25f);
        func_00472E40(3);
        switch (current_level[0]) {
        case 6:
        case 0x1A:
        case 0x2E:
            color = func_00472E40(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        default:
            color = func_00472E40(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        particle = func_L00_0061AB40(&position, &velocity, (func_00472E70(70, 120) * 5 + 2) / 6, color, -2, 0x7F, 0,
                                     size * 210000.0f, size * 210000.0f, fall * 0.00040000002f, 0);
        if (particle != 0) {
            particle[2] = D_00298A58[0x61][func_00472E40(3) + 10];
            particle[3] = 0x44;
        }
    }
}
