/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

/* Returns 1 when the moby's state is 3, 5 or 7. */
s32 func_L05_004E00A8(Type1 *moby) {
    s32 result;
    u8 state;

    state = moby->f20;
    result = 0;
    if ((state == 5) || (state == 3) || (state == 7)) {
        result = 1;
    }
    return result;
}
