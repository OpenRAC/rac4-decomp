#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x440];
    s32 target;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the word at +0x440 of the moby's pvars, which the path ship uses as the moby it is
   after. */
s32 func_L10_004D43D0(Type1 *moby) {
    return moby->vars->target;
}
