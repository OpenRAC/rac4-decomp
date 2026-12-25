#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x410];
    s32 f410;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};

s32 func_L01_004E35D0(void *);
s32 func_L01_004E3748(void *);


/* When the pvars word at +0x410 is set and the boss is destroyed, sets it up again. */
void func_L01_004E33D0(Type1 *moby) {
    if ((moby->fAC->f410 != 0) && (func_L01_004E3748(moby) != 0)) {
        func_L01_004E35D0(moby);
    }
}
