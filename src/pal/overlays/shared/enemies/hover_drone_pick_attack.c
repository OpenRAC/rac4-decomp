/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 rand_below(s32);

/* Picks the drone's attack from its capability bytes, health and distance from home: returns 0,
   1, 2 or 3. */
s32 hover_drone_pick_attack(u8 *moby) {
    union { vu0_q q; f32 x; } slot0;
    u8 value1;
    u8 value2;
    s32 value3;
    u8 *vars;
    u8 value5;
    u8 value6;
    u8 value7;
    u8 value8;
    s16 value9;
    s32 value10;
    f32 scalar11;
    u8 value12;
    u8 value13;
    vu0_q aim_point;
    vu0_q home;
    vu0_q offset;
    u8 value17;
    s32 value18;

    vars = *(u8 **)(moby + 0xAC);
    value5 = *(u8 *)(vars + 0x60D);
    if (value5 == 0) {
        value6 = *(u8 *)(vars + 0x60C);
        value1 = value6;
        goto block21;
    }
    value7 = *(u8 *)(vars + 0x60F);
    if (value7 == 0) {
        value8 = *(u8 *)(vars + 0x60C);
        value1 = value8;
        goto block21;
    }
    value9 = *(s16 *)(vars + 0x608);
    value10 = *(s32 *)(vars + 0x284);
    scalar11 = *(f32 *)(vars + 0x280);
    if ((scalar11 <= (f32)((value10 - value9))) != 0) {
        value3 = 3;
        goto block45;
    }
    value12 = *(u8 *)(vars + 0x60C);
    value1 = value12;
block21: ;
    if (value1 != 0) {
        value13 = *(u8 *)(vars + 0x610);
        value2 = value13;
        goto block38;
    }
    aim_point = *(vu0_q *)(vars + 0x310);
    home = *(vu0_q *)(vars + 0x590);
    offset = vu0_sub_xyz(home, aim_point);
    slot0.q = vu0_sum_xy(vu0_mul(offset, offset));
    if ((vec_x(slot0.q) < 36.0f) != 0) {
        value3 = 2;
        goto block45;
    }
    value17 = *(u8 *)(vars + 0x610);
    value2 = value17;
block38: ;
    if (value2 == 0 || rand_below(2) != 0) {
        value3 = 1;
        goto block45;
    }
    value3 = 0;
block45: ;
    return value3;
}
