/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

s32 func_L01_00591C58(s32, s32);

/* Sets animation 1 when the moby is in state 1, 4 or 8. */
void func_L01_005129B0(Type1 *moby) {
    u8 state;

    state = moby->f20;
    if ((state == 1) || (state == 4) || (state == 8)) {
        func_L01_00591C58(moby, 1);
    }
}
