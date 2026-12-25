#include "common.h"

typedef struct Shot Shot;
typedef struct ShotVars ShotVars;
struct ShotVars {
    char _p0[0x54];
    s32 color_index;
};
struct Shot {
    char _p0[0xAC];
    ShotVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the color index of a shot; -1 means the default color of its kind. */
void func_L01_00428BE0(Shot *shot, s32 color_index) {
    shot->fAC->color_index = color_index;
}
