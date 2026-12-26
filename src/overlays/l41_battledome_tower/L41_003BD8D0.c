#include "common.h"

typedef struct Moby Moby;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x268];
    s32 f2E0;
};
struct Moby {
    char _p0[0xAC];
    Type2 *pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x268 of the moby's private data. */
s32 func_L41_003BD8D0(Moby *moby) {
    return moby->pvars->f2E0;
}
