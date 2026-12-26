#include "common.h"
#include "names/levels.h"

/* Clears the word at +0x94 of the moby's private data. */
void door_request_open(u8 *moby) {
    *(s32 *)(*(u8 **)(moby + 0xAC) + 0x94) = 0;
}
