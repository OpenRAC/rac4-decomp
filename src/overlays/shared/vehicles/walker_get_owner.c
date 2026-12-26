#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct WalkerVars WalkerVars;
struct WalkerVars {
    char _p0[0x320];
    s32 owner;
};
struct Type1 {
    char _p0[0xAC];
    WalkerVars *fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x320 of the walker data. */
s32 walker_get_owner(Type1 *moby) {
    return moby->fAC->owner;
}
