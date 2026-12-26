#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvars +0x3E8. */
s32 drone_get_spawn_record(Moby *moby) {
    return moby->vars + 0x3E8;
}
