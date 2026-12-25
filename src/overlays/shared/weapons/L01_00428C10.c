#include "common.h"

typedef struct Shot Shot;
typedef struct ShotVars ShotVars;
struct ShotVars {
    char _p0[0x44];
    s32 skip;
};
struct Shot {
    char _p0[0xAC];
    ShotVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the moby at vars +0x44 of a shot, the one whose hit does not count. */
void func_L01_00428C10(Shot *shot, s32 skip_moby) {
    shot->fAC->skip = skip_moby;
}
