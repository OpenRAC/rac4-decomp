/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 walker_is_sunk(u8 *, u8 *);
extern s32 game_frame_count;

/* Returns true when the legs are busy: state 3, `walker_is_sunk` set, a nonzero velocity, a
   pending entry at +0x50 or less than 30 frames after the frame at +0x48. */
s32 walker_legs_is_moving(u8 *moby) {
    union { vu0_q q; f32 x; } slot0;
    u8 *vars;
    u8 *vehicle_ops;
    s32 value3;
    s32 value4;
    u8 *ptr5;
    vu0_q vec6;
    s32 i;

    if (moby != 0) {
        goto block9;
    }
    return 0;
block9: ;
    vars = *(u8 **)(moby + 0xAC);
    vehicle_ops = *(u8 **)(vars + 0x4C);
    if (*(u8 *)(moby + 0x20) == 3) {
        return 1;
    }
    value3 = walker_is_sunk(moby, vars);
    if (value3 == 0) {
        value4 = *(s32 *)(vehicle_ops + 0x40);
        goto block21;
    }
    return 1;
block21: ;
    ptr5 = ((u8 *(*)(s32))value4)(*(s32 *)(moby + 0xB8));
    vec6 = *(vu0_q *)(ptr5);
    slot0.q = vu0_dot_xyz(vec6, vec6);
    if ((1.0000001e-06f < vec_x(slot0.q)) != 0) {
        return 1;
    }
    i = 0;
    for (; i < 2; ++i) {
        if (*(s32 *)(((vars + 0x50) + (i * 4))) >= 0) {
            return 1;
        }
    }
    return (game_frame_count < (s32)((u32)(*(s32 *)(vars + 0x48)) + (u32)(30)));
}
