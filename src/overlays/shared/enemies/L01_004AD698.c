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

s32 func_L01_004AD9F8(void *);
void func_L01_004ADF78(void *);
s32 func_L01_004ADFB0(void *);


/* Once the moby is destroyed and vars member 0x3C0 is set, runs func_L01_004AD9F8 and
   func_L01_004ADF78 on it. */
void func_L01_004AD698(Type1 *moby) {
    if ((moby->vars->f3C0 != 0) && (func_L01_004ADFB0(moby) != 0)) {
        func_L01_004AD9F8(moby);
        func_L01_004ADF78(moby);
    }
}
