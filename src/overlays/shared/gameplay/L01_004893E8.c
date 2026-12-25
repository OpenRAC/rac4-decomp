#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x88];
    s32 attachment;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns whether the beam has an attachment. */
s32 func_L01_004893E8(Type1 *moby) {
    return moby->vars->attachment != 0;
}
