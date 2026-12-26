#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct TurretVars TurretVars;
struct TurretVars {
    char _p0[0x254];
    s32 owner;
};
struct Type1 {
    char _p0[0xAC];
    TurretVars *fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the turret's owner moby. */
s32 turret_get_owner(Type1 *moby) {
    return moby->fAC->owner;
}
