#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x430];
    s32 f410;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L01_004E35D0(void *);
s32 func_L05_004DB948(void *);


/* Sets the boss up again with func_L01_004E35D0 when the word at +0x430 of its private data is
   set and it is in its destroyed state. */
void func_L05_004DB540(Type1 *moby) {
    if ((moby->vars->f410 != 0) && (func_L05_004DB948(moby) != 0)) {
        func_L01_004E35D0(moby);
    }
}
