#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby's class is one of the eight classes 0x1ABA to 0x1AC1, probably the
   weapon pickups. */
s32 pickup_is_weapon_class(u8 *moby) {
    return (u16)(*(u16 *)(moby + 0xBC) - 0x1ABA) < 8;
}
