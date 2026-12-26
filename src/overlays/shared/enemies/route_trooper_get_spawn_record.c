#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address 0x438 bytes past the moby's vars pointer value. */
s32 route_trooper_get_spawn_record(Moby *moby) {
    return moby->vars + 0x438;
}
