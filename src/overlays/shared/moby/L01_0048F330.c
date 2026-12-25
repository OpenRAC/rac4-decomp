#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvars +0xE0. */
s32 func_L01_0048F330(Type1 *moby) {
    return moby->fAC + 0xE0;
}
