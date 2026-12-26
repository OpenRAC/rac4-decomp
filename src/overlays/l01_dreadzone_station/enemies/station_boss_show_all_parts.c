#include "common.h"
#include "names/levels.h"

/* Writes 0x7FFF to the halfword at +0x74 of the moby. */
void station_boss_show_all_parts(void *moby) {
    *(u16*)((u8*)moby + 0x74) = 0x7fff;
}
