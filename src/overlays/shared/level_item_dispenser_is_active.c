#include "common.h"
#include "names/levels.h"

/* Returns whether the moby's state is other than 4. */
s32 level_item_dispenser_is_active(u8 *moby) {
    return moby[0x20] != 4;
}
