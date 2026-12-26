#include "common.h"
#include "names/levels.h"

/* Clears bit 1 of the moby's mode bits (+0x34). */
void shield_beam_turret_restore_from_pool(void *moby) {
    *(u16*)((u8*)moby + 0x34) &= 0xfffd;
}
