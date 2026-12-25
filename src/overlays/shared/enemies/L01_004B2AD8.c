#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x410];
    s32 f410;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L01_004B2D40(void *);
void func_L01_004B3CC8(void *);
s32 func_L01_004B3D18(void *);


/* When vars member 0x410 is set and the trooper is destroyed, resets it and runs
   func_L01_004B3CC8. */
void func_L01_004B2AD8(Type1 *moby) {
    if ((moby->vars->f410 != 0) && (func_L01_004B3D18(moby) != 0)) {
        func_L01_004B2D40(moby);
        func_L01_004B3CC8(moby);
    }
}
