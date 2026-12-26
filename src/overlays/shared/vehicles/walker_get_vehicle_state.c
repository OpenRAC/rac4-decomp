#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct WalkerVars WalkerVars;
struct WalkerVars {
    char _p0[0x2E0];
    s32 vehicle;
};
struct Type1 {
    char _p0[0xAC];
    WalkerVars *fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the vehicle state pointer at +0x2E0 of the walker data. */
s32 walker_get_vehicle_state(Type1 *moby) {
    return moby->fAC->vehicle;
}
