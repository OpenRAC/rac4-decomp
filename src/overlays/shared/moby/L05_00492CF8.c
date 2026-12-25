#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address at offset 0x188 in the object's vars. */
s32 func_L05_00492CF8(Type1 *moby) {
    return moby->fAC + 0x188;
}
