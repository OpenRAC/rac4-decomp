#include "common.h"
#include "names/levels.h"
/* Sets the byte at pvars+0x1AC of the object to 1. */
void sweeping_beam_activate(void *moby) {
    (*(s8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x1AC)) = 1;
}
