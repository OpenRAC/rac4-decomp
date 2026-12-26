#include "common.h"
#include "names/levels.h"

extern void hero_update_joint_spring(void *, void *);

// Reset the +0x2E56 counter and run `hero_update_joint_spring` for each of the 0x12 entries.
void hero_update_joint_springs(u8 *player) {
    s32 i;
    *(s16 *)(player + 0x2E56) = 0;
    for (i = 0; i < 0x12; i++) {
        hero_update_joint_spring(player, player + 0x820 + i * 0xB0);
    }
}
