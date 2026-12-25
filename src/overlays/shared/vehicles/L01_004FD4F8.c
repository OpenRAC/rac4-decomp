#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Sets the turret's owner and parent moby, and copies the turret's bytes at +0x30 and +0x32 to
   its walker base and legs, or +0x32 to its ground base. */
s32 func_L01_004FD4F8(Type1 *moby) {
    return moby->fAC + 0x2B0;
}
