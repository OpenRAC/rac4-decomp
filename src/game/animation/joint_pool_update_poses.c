#include "common.h"
#include "names/game.h"
extern void moby_update_pose(s32);
extern u8 *D_221450;
extern s32 D_221464;
/* Rebuilds the pose of every moby that has a live block in the joint pool. */
void joint_pool_update_poses(void) {
    s32 i = 0;
    if (D_221464 > 0) {
        do {
            u8 *entry = (u8 *)(i * 8 + (u32)D_221450);
            if (entry[7] != 0) goto next;
            moby_update_pose(*(s32 *)entry);
        next:
            i++;
        } while (i < D_221464);
    }
}
