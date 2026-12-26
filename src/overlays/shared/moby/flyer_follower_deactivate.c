/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L05_0057F4B0();
s32 moby_set_state_level(s32, s32, s32);
s32 func_L05_0055FAC8(s32);

/* Calls two routines on the object and then puts it in state 2. */
void flyer_follower_deactivate(s32 moby) {
    func_L05_0057F4B0();
    func_L05_0055FAC8(moby);
    moby_set_state_level(moby, 2, -1);
}
