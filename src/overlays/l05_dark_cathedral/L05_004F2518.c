#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x3C0];
    s32 f410;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L05_004F25F0(void *);
s32 func_L05_004F32E0(void *);


/* Resets the flying rider when the word at +0x3C0 of its private data is set and it is in its
   destroyed state. */
void func_L05_004F2518(Type1 *moby) {
    if ((moby->vars->f410 != 0) && (func_L05_004F32E0(moby) != 0)) {
        func_L05_004F25F0(moby);
    }
}
