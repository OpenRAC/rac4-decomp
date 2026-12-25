#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x320];
    s32 f320;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x320 of the walker data. */
s32 func_L01_004EB1B8(Type1 *moby) {
    return moby->fAC->f320;
}
