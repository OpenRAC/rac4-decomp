#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvar+0x238. */
s32 shield_beam_turret_get_spawn_record(Moby *moby) {
    return moby->vars + 0x238;
}
