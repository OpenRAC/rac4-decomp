#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 *level_camera_records;
/* Tests the word at +0x108 of the state of the moby's scene slot; when it is set, clears it and
   returns 1, else returns 0. */
s32 camera_scene_take_mode_flag(u8 *moby)
{
    u8 *state = *(u8 **)(level_camera_records + *(s16 *)(moby + 0x84) * 32 + 0x1C);
    if (*(s32 *)(state + 0x108) != 0) {
        *(s32 *)(state + 0x108) = 0;
        return 1;
    }
    return 0;
}
