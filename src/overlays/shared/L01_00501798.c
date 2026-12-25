#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address at offset 0x108 of the moby's pvars. */
s32 func_L01_00501798(Type1 *moby) {
    return moby->fAC + 0x108;
}
