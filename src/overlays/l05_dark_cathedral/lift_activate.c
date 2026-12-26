#include "common.h"
#include "names/levels.h"
/* Sets the flag byte at +0xBD of the moby's private data. */
void lift_activate(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 189) = 1;
}
