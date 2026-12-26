/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern vu0_q func_L01_004B53C8(u8 *);
extern s32 rand_below(s32);

/* Picks a trooper's attack: returns 0 when its enemy is within 6 units (in xy) and is not class
   0x2038; otherwise 1, or 2 with a one in three chance when vars+0x685 is set. */
s32 route_trooper_pick_attack(u8 *moby) {
    union { vu0_q q; f32 x; } slot0;
    u8 value1;
    s32 value2;
    u8 *vars;
    u8 *enemy;
    u8 value5;
    vu0_q target_position;
    vu0_q offset;
    u8 value8;
    s32 value9;

    vars = *(u8 **)(moby + 0xAC);
    enemy = *(u8 **)(vars + 0x320);
    if (enemy == 0) {
        goto block13;
    }
    if (*(s16 *)(enemy + 0xBC) == 0x2038) {
        value5 = *(u8 *)(vars + 0x685);
        value1 = value5;
        goto block30;
    }
block13: ;
    target_position = func_L01_004B53C8(moby);
    offset = vu0_sub_xyz(*(vu0_q *)(moby + 0x10), target_position);
    slot0.q = vu0_sum_xy(vu0_mul(offset, offset));
    if ((36.0f < vec_x(slot0.q)) == 0) {
        goto block39;
    }
    value8 = *(u8 *)(vars + 0x685);
    value1 = value8;
block30: ;
    if (value1 && !rand_below(3)) {
        return 2;
    }
    return 1;
block39: ;
    return 0;
}
