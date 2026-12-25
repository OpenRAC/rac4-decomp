#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at offset 0x438 in the moby pvars. */
s32 func_L01_0045D4E0(Type1 *moby) {
    return moby->pvars + 0x438;
}
