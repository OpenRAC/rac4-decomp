#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern f32 func_L00_005E6118(f32, f32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Sets up a monitor in state 0: its draw values, a random value at +0xC of its variables and its home position,
   then moves it to state 1. Returns 1 when it did, or when the moby has no variables, whose state is then only
   counted up once. */
s32 monitor_init_vars(u8 *arg0)
{
    u8 *s1;

    s1 = *(u8 **)(arg0 + 0xAC);
    if (s1 == NULL) {
        if (arg0[0x20] == 0) {
            arg0[0x20] += 1;
        }
        return 1;
    }
    if (arg0[0x20] != 0) {
        return 0;
    }
    arg0[0x30] = 0xFF;
    *(s16 *)(arg0 + 0x32) = 0x200;
    *(f32 *)(s1 + 0xC) = func_L00_005E6118(0.01f, 0.12f);
    *(s32 *)(s1 + 0x4) = -1;
    *(u128 *)(s1 + 0x30) = *(u128 *)(arg0 + 0x10);
    moby_set_state_level(arg0, 1, -1);
    return 1;
}
