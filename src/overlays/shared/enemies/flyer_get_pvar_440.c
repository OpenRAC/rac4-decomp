#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address pvar+0x440 of the object. */
s32 flyer_get_pvar_440(Type1 *moby) {
    return moby->fAC + 0x440;
}
