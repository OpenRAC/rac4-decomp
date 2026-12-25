#include "common.h"

typedef struct ShotMoby ShotMoby;
typedef struct ShotVars ShotVars;
struct ShotVars {
    char _p0[0x40];
    s16 life;
};
struct ShotMoby {
    char _p0[0xAC];
    ShotVars *vars;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the halfword at +0x40 of the shot's private data, its frames of life. */
void func_L05_003EAB00(ShotMoby *shot, s16 frames) {
    shot->vars->life = frames;
}
