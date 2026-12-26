#include "common.h"
#include "names/levels.h"

/* Sets the moby's update distance byte at +0x30 to 0xFF. */
void moby_set_always_update(void *moby) {
    *(u8*)((u8*)moby + 0x30) = 0xff;
}
