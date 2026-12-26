#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void station_boss_revive(u8 *);
extern void moby_launch_forward(u8 *, f32, f32);
extern void moby_start_action_pal(u8 *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(u8 *, s32, s32);
extern void station_boss_action_callback(void);

// When arg1 is 0: calls `station_boss_revive`, `moby_launch_forward` with the two floats at arg2
// times 0.02, registers `station_boss_action_callback` through `moby_start_action_pal` and sets state 0x18, 6.
void station_boss_handle_message(u8 *arg0, s32 arg1, f32 *arg2) {
    if (arg1 == 0) {
        station_boss_revive(arg0);
        moby_launch_forward(arg0, arg2[0] * 0.020000001f, arg2[1] * 0.020000001f);
        moby_start_action_pal(arg0, 2, (void *)station_boss_action_callback, 0, 0, 0, 0.0f);
        func_00474368(arg0, 0x18, 6);
    }
}
