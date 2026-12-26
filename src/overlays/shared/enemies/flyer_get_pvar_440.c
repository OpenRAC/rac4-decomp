#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address pvar+0x440 of the object. */
s32 flyer_get_pvar_440(Moby *moby) {
    return moby->vars + 0x440;
}
