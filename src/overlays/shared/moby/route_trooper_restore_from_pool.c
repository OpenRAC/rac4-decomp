#include "common.h"
#include "names/levels.h"

/* Clears bit 1 (value 2) of the halfword at 0x34, a moby's mode flags. */
void route_trooper_restore_from_pool(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
