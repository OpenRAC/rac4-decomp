#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60A0(s32);
extern void moby_set_state_level(void *, s32, s32);

// Map the returned action value to its corresponding state transition.
void jumping_bot_enter_random_state(void *object) {
    s32 action = func_L00_005E60A0(3);

    switch (action) {
    case 0:
        moby_set_state_level(object, 0x17, -1);
        return;
    case 1:
        moby_set_state_level(object, 0x15, -1);
        return;
    case 2:
        moby_set_state_level(object, 0x16, -1);
        return;
    }
}
