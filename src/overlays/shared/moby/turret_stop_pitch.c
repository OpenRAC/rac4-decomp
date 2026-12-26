#include "common.h"
#include "names/levels.h"
/* Clears the word at +0x254 of the moby's vars, the turret's pitch speed. */
void turret_stop_pitch(void *moby) {
    (*(s32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x254)) = 0;
}
