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

s32 func_L01_00468D48(void *);
s32 func_L01_004696B0(void *);
s32 func_L01_00469C88(void *);


/* Resets the bot when the word at vars+0x410 is set and it is in mode 8, state 27 without the
   flag at vars+0x458. */
void func_L01_00468B60(Type1 *moby) {
    if ((moby->fAC->f410 != 0) && (func_L01_00469C88(moby) != 0)) {
        func_L01_00468D48(moby);
        func_L01_004696B0(moby);
    }
}
