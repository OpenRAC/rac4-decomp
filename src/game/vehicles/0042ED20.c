#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x2B4];
    s32 f2B4;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};

/* Stores the riding hero's index in the object's variables (+0x2B4). */
void func_0042ED20(Type1 *moby, s32 hero_index) {
    moby->fAC->f2B4 = hero_index;
}
