#include "common.h"
#include "names/levels.h"

extern void func_00494F80(void *);
extern void func_L00_005F6AE0(void *, s32, void *, s32, s32, s32, f32);
extern void moby_set_state_level(void *, s32, s32);
extern void combat_bot_arrive_action(void);

// Run func_00494F80; for mode 3 also start action 0xC with the callback
// `combat_bot_arrive_action` and move to state 1 (1).
void combat_bot_handle_message(void *object, s32 mode) {
    func_00494F80(object);
    if (mode == 3) {
        func_L00_005F6AE0(object, 0xC, combat_bot_arrive_action, 0, 0, 1, 0.0f);
        moby_set_state_level(object, 1, 1);
    }
}
