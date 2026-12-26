#include "common.h"
#include "names/levels.h"

s32 tip_marker_link_is_unlocked(u8 *a0);

/* Sets byte 0x7F of the moby's pvars when `tip_marker_link_is_unlocked` reports true for it. */
void tip_marker_flag_unlocked(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (tip_marker_link_is_unlocked(moby)) {
        vars[0x7F] = 1;
    }
}
