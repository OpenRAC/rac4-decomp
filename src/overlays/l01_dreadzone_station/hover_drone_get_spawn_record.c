#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address 0x438 bytes into the moby's pvars. */
s32 hover_drone_get_spawn_record(Moby *moby) {
    return moby->pvars + 0x438;
}
