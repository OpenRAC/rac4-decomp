#include "common.h"

typedef struct Shot Shot;
typedef struct ShotVars ShotVars;
struct ShotVars {
    char _p0[0x28];
    s32 flags;
};
struct Shot {
    char _p0[0xAC];
    ShotVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the damage flags of a shot. */
void func_L01_00428C00(Shot *shot, s32 flags) {
    shot->fAC->flags = flags;
}
