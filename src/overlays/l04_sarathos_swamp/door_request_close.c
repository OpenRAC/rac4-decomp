#include "common.h"
#include "names/levels.h"

/* Sets the word at +0x94 of the moby's private data to 1. */
void door_request_close(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0xAC) + 0x94) = 1;
}
