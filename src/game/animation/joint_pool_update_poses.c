#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void moby_update_pose(s32);
extern u8 *joint_pool_entries_short;
extern s32 joint_pool_entry_count_short;
/* Rebuilds the pose of every moby that has a live block in the joint pool. */
void joint_pool_update_poses(void) {
    s32 i = 0;
    if (joint_pool_entry_count_short > 0) {
        do {
            u8 *entry = (u8 *)(i * 8 + (u32)joint_pool_entries_short);
            if (entry[7] != 0) goto next;
            moby_update_pose(*(s32 *)entry);
        next:
            i++;
        } while (i < joint_pool_entry_count_short);
    }
}
