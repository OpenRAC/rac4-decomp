#include "common.h"
#include "names/levels.h"

/* Returns 1 when the first word of the moby's pvars is positive. */
s32 item_stand_has_item(u8 *moby) {
    return *(s32 *)(*(u8 **)(moby + 0xAC)) > 0;
}
