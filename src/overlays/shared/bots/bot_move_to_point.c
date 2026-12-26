/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

extern void func_L00_0061E448(void *, vu0_q, f32, f32);
extern void func_L01_005AB480(void *, vu0_q, f32, f32);

/* Moves the object towards the target, faster when the +0x614 byte of its variables is set. */
void bot_move_to_point(void *object, vu0_q target, f32 heading)
{
    if (*(*(u8 **)((u8 *)object + 0xAC) + 0x614) != 0) {
        func_L01_005AB480(object, vu0_add_z(target, vu0_const_x(0x40000000)), 0.18333334f, heading);
    } else {
        func_L00_0061E448(object, target, 0.116666675f, heading);
    }
}
