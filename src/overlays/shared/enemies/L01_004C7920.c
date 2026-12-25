#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x3C0];
    s32 f3C0;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L01_004C7AC0(void *);
s32 func_L01_004C8070(void *);
s32 func_L01_004C80A8(void *);


/* When the drone has a squad pointer (pvars +0x3C0) and is destroyed, starts it again and runs
   the follow-up call on it. */
void func_L01_004C7920(Type1 *moby) {
    if ((moby->vars->f3C0 != 0) && (func_L01_004C80A8(moby) != 0)) {
        func_L01_004C7AC0(moby);
        func_L01_004C8070(moby);
    }
}
