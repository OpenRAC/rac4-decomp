#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60A0(s32);
extern void moby_reaction_vars_setup();
typedef int u128 __attribute__((mode(TI)));

// Starts a state-9 action (variant by func_L00_005E60A0(4)), sets a flag and copies the object position.
void flying_enemy_start_spawn_action(u8 *arg0) {
    u8 *linked = *(u8 **)(arg0 + 0xAC);
    u8 *blk = linked + 0x200;
    if (func_L00_005E60A0(4) == 0) {
        moby_reaction_vars_setup(arg0, 9, 4, 5, -1, 0xFFFF, 0xFFFF, 10, -1);
    } else {
        moby_reaction_vars_setup(arg0, 9, 4, 2, 7, 0xFFFF, 0xFFFF, 10, -1);
    }
    blk[0x11] = 1;
    *(u128 *)(linked + 0x5D0) = *(u128 *)(arg0 + 0x10);
}
