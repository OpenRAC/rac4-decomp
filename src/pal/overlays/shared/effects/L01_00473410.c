/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    u8 *x10;
} Sprites;

extern Sprites D_00298A58;
s32 D_L01_00221A20[2] = {0xDF5786AE, 0xDF2E475C};
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns a burst of twenty particles scattered around a point. */
void func_L01_00473410(vu0_q center) {
    vu0_q pos;
    vu0_q velocity = vu0_pack(vu0_pair_const(0x3C75C290, 0), vu0_pair_const(0, 0));
    s32 i;

    for (i = 0; i < 20; i++) {
        func_00473078(&pos, 0.0f, 1.25f);
        pos = vu0_add_xyz(pos, center);
        {
            s32 color = D_L01_00221A20[func_00472E40(2)];
            s32 life = (func_00472E70(100, 160) * 5 + 2) / 6;
            s32 rgb = color & 0xFFFFFF;
            s32 spin = func_00472E70(-1, 1);
            f32 t = func_00472EB8(0.2f, 0.8f);
            u8 *particle = func_00495C00(&pos, &velocity, life, spin, color, rgb, 0, 210000.0f, 315000.0f, t);

            if (particle != NULL) {
                particle[2] = D_00298A58.x10[0];
                particle[3] = 0x44;
            }
        }
    }
}
