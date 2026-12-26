#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 camera_volume_slots[][32][64];
extern s32 active_camera_volumes;

// Zero byte 0x1D of each of the 32 rows of strip arg0, then mark slot arg0 of `active_camera_volumes` as -1.
void camera_volumes_clear(s32 arg0) {
    s32 i;
    for (i = 0; i < 32; i++) {
        camera_volume_slots[arg0][i][0x1D] = 0;
    }
    (&active_camera_volumes)[arg0] = -1;
}
