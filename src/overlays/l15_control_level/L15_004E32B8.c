#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 func_L13_004DC518(u8 *);
extern void moby_damage_queue_hit(u8 *, u8 *, s32, f32, vu0_q, vu0_q);
extern s32 D_002236A0[2];
extern s32 D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];

static __inline__ s32 higher(f32 a, f32 b) {
    s32 r = a > b;
    return (u8)r;
}

/* Counts the live members of the moby group given at +0x270 of the pvars, and queues a damage
   hit of 1000 on any more than 10 units below the point in D_002236A0. */
s32 func_L15_004E32B8(u8 *moby) {
    u8 *pvars;
    s16 *member_id;
    s32 count;
    s32 index;
    u8 *member;

    pvars = *(u8 **)(moby + 0xAC);
    member_id = D_00288B20[*(s32 *)(pvars + 0x270)];
    count = 0;
    for (;;) {
        index = *(s32 *)(pvars + 0x270);
        if ((index & 0xFF) == 0xFF)
            break;
        if (D_002226E0 < index)
            break;
        if (member_id == 0)
            break;
        if (member_id[-1] < 0 && member_id != D_00288B20[index])
            break;
        member = (u8 *)(((u32)D_00222694) + ((((u32)(*(u16 *)member_id)) & 0x7FFF) << 8));
        if (member == 0)
            break;
        if (func_L13_004DC518(member) == 0) {
            if (higher(vu0_lane_z(*(vu0_q *)D_002236A0) - 10.0f, vu0_lane_z(*(vu0_q *)(member + 0x10)))) {
                vu0_q low = vu0_pair_const_q(0, 0);
                vu0_q high = vu0_pair_const_q(0, 0x3F800000);
                moby_damage_queue_hit(member, moby, 0x800, 1000.0f, *(vu0_q *)(moby + 0x10), vu0_join(low, high));
            }
            count += 1;
        }
        member_id += 1;
    }
    return count;
}
