#include "common.h"

// Set pvar+0x4 to 25 when the moby exists.

typedef struct Type2 {
    s32 f0;
    s32 fuse;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

/* Sets the fuse at pvars+4 to 25 frames when the moby exists. */
void func_L08_004D1BD8(Type1 *moby) {
    if (moby != 0) {
        moby->vars->fuse = 25;
    }
}
