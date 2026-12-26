#include "common.h"
#include "names/levels.h"

/* Clears the flag byte at +0xBD of the moby's private data. */
void lift_deactivate(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xBD) = 0;
}
