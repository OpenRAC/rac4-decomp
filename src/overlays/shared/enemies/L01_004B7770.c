#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x610];
    u8 f610;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L00_005E60A0(s32);

/* Returns 1, except when vars+0x610 is set and func_L00_005E60A0(2) returns 0, when it returns
   0. The result chooses the drone's reposition state. */
s32 func_L01_004B7770(Type1 *moby) {
    s32 result = 1;
    if (moby->vars->f610 != 0) {
        if (func_L00_005E60A0(2) == 0) goto zero;
        result = 1;
    }
    return result;
zero:
    return 0;
}
