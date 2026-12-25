#include "common.h"
#include "names/levels.h"

/* stores the five incoming words into the menu-parameter globals */
s32 D_00221590 = 0;
s32 D_00221594 = 0;
s32 D_00221598 = 0;
s32 D_0022159C = 0;
extern s32 D_002232E8;

void mp_profile_editor_set_preview_clip(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    D_002232E8 = arg0;
    D_00221590 = arg1;
    D_00221594 = arg2;
    D_00221598 = arg3;
    D_0022159C = arg4;
}
