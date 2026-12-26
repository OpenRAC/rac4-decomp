#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_profile_editor_preview_clip;
s32 D_L00_00221650 = 0;
s32 D_L00_00221654 = 0x190;
s32 D_L00_00221658 = 0;
s32 D_L00_0022165C = 0x82;

void mp_profile_editor_set_preview_clip(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    mp_profile_editor_preview_clip = arg0;
    D_L00_00221650 = arg1;
    D_L00_00221654 = arg2;
    D_L00_00221658 = arg3;
    D_L00_0022165C = arg4;
}
