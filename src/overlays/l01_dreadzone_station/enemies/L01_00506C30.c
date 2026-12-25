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

s32 func_L01_00506D68(void *);
s32 func_L01_00506E90(void *);


/* Runs the boss's removal when its flag at +0x410 is set and func_L01_00506E90 says so. */
void func_L01_00506C30(Type1 *moby) {
    if ((moby->fAC->f410 != 0) && (func_L01_00506E90(moby) != 0)) {
        func_L01_00506D68(moby);
    }
}
