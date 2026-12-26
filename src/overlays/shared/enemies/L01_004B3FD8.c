#include "common.h"

typedef struct Moby Moby;
struct Moby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address 0x438 bytes past the moby's vars pointer value. */
s32 func_L01_004B3FD8(Moby *moby) {
    return moby->vars + 0x438;
}
