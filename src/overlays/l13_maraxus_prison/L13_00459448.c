#include "common.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at +0x30 of the moby's pvars. */
s32 func_L13_00459448(Moby *moby) {
    return moby->vars + 0x30;
}
