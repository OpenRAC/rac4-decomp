#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby's state is 2 or 3. */
s32 station_target_is_active(void *moby) {
    return (u8)(*(u8*)((u8*)moby + 0x20) - 2) < 2;
}
