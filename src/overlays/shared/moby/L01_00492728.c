#include "common.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0xAC];
    s32 pvars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address of the block at pvars +0x440. */
s32 func_L01_00492728(MobyView *moby) {
    return moby->pvars + 0x440;
}
