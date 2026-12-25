#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x9C];
    s32 target;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the target the moby holds (pvar+0x9C). */
s32 func_L01_00481858(Type1 *moby) {
    return moby->vars->target;
}
