#include "common.h"
#include "names/levels.h"

typedef struct ShotMoby ShotMoby;
typedef struct ShotColorVars ShotColorVars;
struct ShotColorVars {
    char _p0[0x54];
    s32 color_index;
};
struct ShotMoby {
    char _p0[0xAC];
    ShotColorVars *fAC;
};
/* Update the observed field through the documented pointer offsets. */

/* Sets the color index of a shot; -1 means the default color of its kind. */
void shot_set_color(ShotMoby *shot, s32 color_index) {
    shot->fAC->color_index = color_index;
}
