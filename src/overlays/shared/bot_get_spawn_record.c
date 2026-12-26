#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at offset 0x438 in the moby pvars. */
s32 bot_get_spawn_record(Moby *moby) {
    return moby->pvars + 0x438;
}
