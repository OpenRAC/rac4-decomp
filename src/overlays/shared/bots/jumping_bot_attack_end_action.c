#include "common.h"
#include "names/levels.h"

extern void func_L00_005F6AE0(void *, s32, s32, s32, s32, s32, f32);
extern void jumping_bot_next_attack(void *arg0);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

// Handle event 4: start the state change or fall back to the default action.
s32 jumping_bot_attack_end_action(u8 *object, s32 event) {
    u8 *state = *(u8 **)(object + 0xAC);
    if (event == 4) {
        if (state[0x504] != 0) {
            func_L00_005F6AE0(object, 0xB, 0, 0, 0, 0, 0.0f);
            moby_set_state_level(object, 0x18, -1);
        } else {
            jumping_bot_next_attack(object);
        }
    }
    return 1;
}
