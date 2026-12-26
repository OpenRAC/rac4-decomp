#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the vector at +0x2B0 of the turret's variables, probably its velocity. */
s32 turret_get_velocity(Type1 *moby) {
    return moby->fAC + 0x2B0;
}
