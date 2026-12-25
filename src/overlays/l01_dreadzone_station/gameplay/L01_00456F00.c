#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x29C];
    s32 f29C;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Stores a value at pvars +0x29C; the lesson script passes 1 when it brings a target out and 0
   at other steps. */
void func_L01_00456F00(Type1 *moby, s32 value) {
    moby->fAC->f29C = value;
}
