#include "common.h"
#include "names/game.h"

extern void anim_build_joint_matrices(s32, u8, s32);
extern void moby_build_pose(void *, s32);

/* When the moby has a joint buffer at +0x58, builds its pose, turns it into matrices there and
   clears bit 0x20 of the byte at +0x55. */
void moby_update_pose(u8 *moby) {
    if (moby != NULL && *(s32 *)(moby + 0x58) != 0) {
        moby_build_pose(moby, 0x70000000);
        anim_build_joint_matrices(*(s32 *)(moby + 0x58), moby[0x57], 0x70000000);
        moby[0x55] = moby[0x55] & 0xDF;
    }
}
