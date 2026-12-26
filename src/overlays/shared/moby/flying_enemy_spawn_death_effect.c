#include "common.h"
#include "names/levels.h"

/* Calls the three-parameter update routine with the global object at 0x0022B20
   and the argument's +0x10 / +0xF0 offsets, passing three zero arguments. */
extern s32 spawn_effect_class_dispatch(s32 unused0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 D_00222B20;

/* Calls `spawn_effect_class_dispatch` with the block at D_00222B20, the moby, its position, the three values
   at moby+0xF0 and three zeros. */
void flying_enemy_spawn_death_effect(s32 moby) {
    spawn_effect_class_dispatch((s32)&D_00222B20, moby, moby + 0x10, moby + 0xF0, 0, 0, 0);
}
