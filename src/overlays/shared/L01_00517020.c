/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

/* Returns 1 when the moby is in state 1 or 4. */
s32 func_L01_00517020(Type1 *moby) {
    s32 result;
    u8 state;

    state = moby->f20;
    result = 0;
    if ((state == 1) || (state == 4)) {
        result = 1;
    }
    return result;
}
