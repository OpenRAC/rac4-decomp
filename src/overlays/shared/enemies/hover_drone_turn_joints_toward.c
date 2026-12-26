/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

// Passes `math_atan2` of the x and y deltas from object+0x10 to target, with object+0xF8, to
// `angle_sub`, negates the result unless bit 0x8000 of object+0x34 is set, clamps it to
// +/-pi/2 and stores 0.25 and 0.75 times it at +0x4F0 and +0x570 of the block at object+0xAC.
void hover_drone_turn_joints_toward(u8 *object, vu0_q target)
{
    u8 *vars;
    f32 angle;

    vars = *(u8 **)(object + 0xAC);
    angle = angle_sub(math_atan2(vec_x(target) - vec_x(*(vu0_q *)(object + 0x10)),
                                        vec_y(target) - vec_y(*(vu0_q *)(object + 0x10))),
                          *(f32 *)(object + 0xF8));
    if (!(*(u16 *)(object + 0x34) & 0x8000)) {
        angle = -angle;
    }
    angle = angle > 1.5707964f ? 1.5707964f : angle;
    angle = angle < -1.5707964f ? -1.5707964f : angle;
    *(f32 *)(vars + 0x4F0) = angle * 0.25f;
    *(f32 *)(vars + 0x570) = angle * 0.75f;
}
