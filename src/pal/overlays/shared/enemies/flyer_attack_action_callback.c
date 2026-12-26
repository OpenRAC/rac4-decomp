#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_start_action_pal(s32, s32, void *, s32, s32, s32, f32);
extern void func_004889E0(s32, s32, f32);
extern void flyer_strike_callback(void);

// When event is 0, calls func_004889E0(moby, 25, 0.0); when it is 4, calls `moby_start_action_pal` with 3 and
// `flyer_strike_callback`, then func_004889E0(moby, 0, 1.0). Returns 1.
s32 flyer_attack_action_callback(s32 moby, s32 event) {
    switch (event) {
    case 0:
        func_004889E0(moby, 0x19, 0.0f);
        break;
    case 4:
        moby_start_action_pal(moby, 3, (void *)flyer_strike_callback, 0, 0, 0, 0.0f);
        func_004889E0(moby, 0, 1.0f);
        break;
    }
    return 1;
}
