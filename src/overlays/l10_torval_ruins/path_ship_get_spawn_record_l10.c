#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at +0x3D8 of the moby's pvars. */
s32 path_ship_get_spawn_record_l10(Moby *moby) {
    return moby->vars + 0x3D8;
}
