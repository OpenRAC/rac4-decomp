#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *level_camera_records_short;

// Store the slot value and mark the matching object busy.
void camera_scene_set_run_mode(u8 *arg0, s32 arg1) {
    u8 *rec = *(u8 **)(arg0 + 0x70);
    s32 obj = *(s32 *)(level_camera_records_short + *(s16 *)(arg0 + 0x84) * 0x20 + 0x1C);

    *(s16 *)(rec + 0x54) = arg1;
    *(s32 *)(obj + 0x108) = 1;
}
