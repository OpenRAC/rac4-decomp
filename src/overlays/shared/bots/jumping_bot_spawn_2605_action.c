#include "common.h"
#include "names/levels.h"

extern void func_L00_005F6AE0(void *, s32, void *, s32, s32, s32, f32);
extern void jumping_bot_spawn_2605_ahead(void *);
extern void moby_set_state_level(void *, s32, s32);

// Apply the action for event 2 or 4 and return success.
s32 jumping_bot_spawn_2605_action(void *object, s32 event) {
    switch (event) {
    case 2:
        jumping_bot_spawn_2605_ahead(object);
        /* fall through */
    case 4:
        func_L00_005F6AE0(object, 8, 0, 0, 0, 0, 0.0f);
        moby_set_state_level(object, 0x14, -1);
        break;
    }
    return 1;
}
