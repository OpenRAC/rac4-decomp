#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005F6AE0(void *, s32, s32, s32, s32, s32, f32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* On message 4, calls func_L00_005F6AE0 with zero float and arguments, then sets state 0xB or 0x1E by the byte at +0x60D. Always returns 1. */
s32 hover_drone_attack_end_callback(u8 *obj, s32 msg) {
    u8 *s1 = *(u8 **)(obj + 0xAC);

    if (msg == 4) {
        func_L00_005F6AE0(obj, 0xB, 0, 0, 0, 0, 0.0f);
        if (s1[0x60D] != 0) {
            moby_set_state_level(obj, 0xB, -1);
        } else {
            moby_set_state_level(obj, 0x1E, -1);
        }
    }
    return 1;
}
