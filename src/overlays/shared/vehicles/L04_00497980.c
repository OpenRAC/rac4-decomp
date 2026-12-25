#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x2D0];
    s32 vehicle;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the vehicle record held in the moby's pvars at +0x2D0. */
s32 func_L04_00497980(Type1 *moby) {
    return moby->fAC->vehicle;
}
