#include "common.h"
#include "names/levels.h"
/* Sets the flag that lets the pack leader leave state 7. */
void flyer_leader_release(void *moby) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x1D3)) = 1;
}
