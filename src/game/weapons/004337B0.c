/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct { u8 pad0[0x10]; vu0_q q10; } Obj;
extern u8 *D_00270918[];
extern void func_00472798(vu0_q *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawns two particles in random directions from an object. */
void func_004337B0(Obj *object, f32 speed)
{
    vu0_q pos[1];
    vu0_q vel[1];
    u32 color;
    s32 i;
    u8 *particle;
    s32 first;

    qzero_r(vel);
    for (i = 0; i < 2; i++) {
        func_00472798(pos, 0.05f, speed);
        color = 0x7F80DFFF;
        pos[0] = vu0_add_xyz(pos[0], object->q10);
        if (rand_below(2)) {
            color = 0x7F407FFF;
        }
        first = rand_int(10, 20);
        particle = func_00494FC8(pos, vel, first, rand_int(-2, 2), color, color & 0xFFFFFF, 31500.002f, 31500.002f, 7.0f, 0);
        if (particle != 0) {
            particle[2] = D_00270918[53][0];
        }
    }
}
