#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

extern s32 moby_is_fallen_l13(u8 *);
extern void moby_damage_queue_hit(u8 *, u8 *, s32, f32, vu0_q, vu0_q);
extern s32 control_boss_arena_center[2];
extern s32 moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];

static __inline__ s32 higher(f32 a, f32 b) {
    s32 r = a > b;
    return (u8)r;
}

/* Counts the live members of the moby group given at +0x270 of the pvars, and queues a damage
   hit of 1000 on any more than 10 units below the point in `control_boss_arena_center`. */
s32 group_prune_fallen(u8 *moby) {
    u8 *pvars;
    s16 *member_id;
    s32 count;
    s32 index;
    u8 *member;

    pvars = *(u8 **)(moby + 0xAC);
    member_id = moby_group_lists[*(s32 *)(pvars + 0x270)];
    count = 0;
    for (;;) {
        index = *(s32 *)(pvars + 0x270);
        if ((index & 0xFF) == 0xFF)
            break;
        if (moby_group_max < index)
            break;
        if (member_id == 0)
            break;
        if (member_id[-1] < 0 && member_id != moby_group_lists[index])
            break;
        member = (u8 *)(((u32)moby_array) + ((((u32)(*(u16 *)member_id)) & 0x7FFF) << 8));
        if (member == 0)
            break;
        if (moby_is_fallen_l13(member) == 0) {
            if (higher(vu0_lane_z(*(vu0_q *)control_boss_arena_center) - 10.0f, vu0_lane_z(*(vu0_q *)(member + 0x10)))) {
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
