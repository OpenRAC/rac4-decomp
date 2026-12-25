#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

void func_L01_00493B48(void *, s32);


/* In state 4 or 1, applies action 2 through func_L01_00493B48. */
void func_L01_00493C88(Type1 *moby) {
    u8 state;

    state = moby->f20;
    if ((state == 4) || (state == 1)) {
        func_L01_00493B48(moby, 2);
    }
}
