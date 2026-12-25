#include "common.h"
#include "names/levels.h"

/* Clears flag 0x2 in the object's flags at +0x34. */
void moby_clear_flag_2(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
