#include "common.h"

typedef struct Shot Shot;
typedef struct ShotVars ShotVars;
struct ShotVars {
    char _p0[0x48];
    s16 life;
};
struct Shot {
    char _p0[0xAC];
    ShotVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets how many frames a shot has left. */
void func_L01_00428BF0(Shot *shot, s16 life) {
    shot->fAC->life = life;
}
