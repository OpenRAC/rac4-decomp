#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

u8 *moby_array = 0;

// If the object is in state 0, run the callback of its linked object (if any), then switch it to state 1.
void func_L06_0049B960(u8 *arg0) {
    s32 index;
    u8 *other;
    u8 *p;

    if (arg0[0x20] == 0) {
        index = **(s32 **)(arg0 + 0xAC);
        if (index != -1) {
            other = moby_array + (index << 8);
            p = func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0, 0x48);
            p = *(u8 **)(p + 0x28);
            ((s32 (*)(u8 *, u8 *, s32))p)(other, arg0, 0);
        }
        moby_set_state_level(arg0, 1, -1);
    }
}
