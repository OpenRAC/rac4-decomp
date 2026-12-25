#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

void func_L01_00493B48(void *, s32);


/* In state 2 or 3, applies action 4 through func_L01_00493B48. */
void func_L01_00493C58(Type1 *moby) {
    if ((u32) (moby->f20 - 2) < 2U) {
        func_L01_00493B48(moby, 4);
    }
}
