#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 func_00525190(void *);
extern void hero_sync_remote_target(void *);

/* Updates the hero's target at +0x1848: for a hero with the flag at +0x266D that can act, copies
   the candidate at +0x19FC once the value at +0x1A20 reaches 0.8; without the flag, calls
   `hero_sync_remote_target` to look it up. */
void shock_cannon_update_target(s32 moby, u8 *hero) {
    u8 flag;
    if (moby != 0 && hero != 0) {
        flag = hero[0x266D];
        if (flag != 0 && func_00525190(hero) != 0) {
            if (*(f32 *)(hero + 0x1A20) >= 0.8f) {
                *(s32 *)(hero + 0x1848) = *(s32 *)(hero + 0x19FC);
            }
        } else if (hero[0x266D] == 0) {
            hero_sync_remote_target(hero);
        }
    }
}
