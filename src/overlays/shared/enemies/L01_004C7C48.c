#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvars +0x3E8. */
s32 func_L01_004C7C48(Type1 *moby) {
    return moby->vars + 0x3E8;
}
