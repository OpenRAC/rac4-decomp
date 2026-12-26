#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *func_006A9160(s32);
extern void joint_turn_vector(s32, s32, s32, s32);
extern s32 is_multiplayer;
s32 D_0022014C = 0;

// Forward to `joint_turn_vector` unless the global is unset or equals 1;
// uses player 0 when none is passed.
void hero_turn_joint_vector(s32 param_a, s32 param_b, void *player) {
    void *object = player;
    if (object == 0) object = func_006A9160(0);
    if (D_0022014C != 0 && is_multiplayer != 1) {
        joint_turn_vector(*(s32 *)((u8 *)object + 0x2EF0), D_0022014C, param_b, param_a);
    }
}
