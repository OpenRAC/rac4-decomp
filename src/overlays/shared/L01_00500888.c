/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1CC];
    s32 f1CC;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};

s32 func_L01_00591BD8(void *, s32, s32);

/* Puts the moby in state 4 when pvar 0x1CC is set and state 5 otherwise, both with animation 2. */
void func_L01_00500888(Type1 *moby) {
    if (moby->fAC->f1CC != -1) {
        func_L01_00591BD8(moby, 4, 2);
        return;
    }
    func_L01_00591BD8(moby, 5, 2);
}
