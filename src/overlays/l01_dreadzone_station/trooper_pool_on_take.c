#include "common.h"
#include "names/levels.h"

/* Clears bit 0x2 of the flags at +0x34 of the moby. */
void trooper_pool_on_take(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
