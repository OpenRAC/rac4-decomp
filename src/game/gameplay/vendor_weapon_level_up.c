#include "common.h"
#include "names/game.h"

extern void weapon_level_up(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

// Calls `weapon_level_up` with the two incoming arguments and fixed trailing arguments.
void vendor_weapon_level_up(s32 arg0, s32 arg1) {
    weapon_level_up(arg0, arg1, 0, 0, 0, 1);
}
