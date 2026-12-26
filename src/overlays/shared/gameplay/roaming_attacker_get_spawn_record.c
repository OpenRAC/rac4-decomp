#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at +0x440 of the moby data. */
s32 roaming_attacker_get_spawn_record(Moby *moby) {
    return moby->vars + 0x440;
}
