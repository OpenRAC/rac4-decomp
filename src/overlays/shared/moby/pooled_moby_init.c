#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Parks the object: saves its position in the pvars, clears the two stored values, hides it,
   drops its collision and puts it in state 1. */
void pooled_moby_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u128 position = *(u128 *)(moby + 0x10);
    *(u128 *)(pvars + 0x0) = position;
    *(s32 *)(pvars + 0x10) = 0;
    *(s32 *)(pvars + 0x14) = 0;
    *(u8 *)(moby + 0x31) = 0;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) |= 1;
    moby_set_state_level(moby, 1, -1);
}
