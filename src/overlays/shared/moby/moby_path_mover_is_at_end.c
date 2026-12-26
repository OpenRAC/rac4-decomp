#include "common.h"
#include "names/levels.h"

/* Returns 1 when the moby's state is 7, the state a path mover enters at the end of its path. */
s32 moby_path_mover_is_at_end(u8 *moby) {
    return moby[0x20] == 7;
}
