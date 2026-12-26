#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 camera_view_callback_counts[2];
extern s32 camera_view_callbacks[][16];

/* Append arg1 to the arg0 list when fewer than 16 entries exist and arg1 is not already present. */
void camera_view_callback_add(s32 arg0, s32 arg1) {
    s32 count = camera_view_callback_counts[arg0];
    s32 i;
    s32 n;

    if (count < 16) {
        for (i = 0; i < count; i++) {
            if (arg1 == camera_view_callbacks[arg0][i]) {
                return;
            }
        }
        n = camera_view_callback_counts[arg0];
        camera_view_callback_counts[arg0] = n + 1;
        camera_view_callbacks[arg0][n] = arg1;
    }
}
